# Cascaded Shadow Maps (CSM) & Physically Based Bloom

> Primary references: LearnOpenGL Guest Articles — *Cascaded Shadow Mapping* (Márton Árbócz, 2021) and *Physically Based Bloom* (Alexander Christensen, 2022; Jorge Jimenez, Call of Duty: Advanced Warfare, ACM SIGGRAPH 2014).

## 1. Cascaded Shadow Maps (CSM)
VERAXIS currently renders a single orthographic shadow map (`ortho(21,53)` / `ortho(32,77)`). In open areas like Vardün, texel density drops across distance.

### Core Algorithm
1. Split camera view frustum into `N` sub-frusta (typically 3–4; e.g., `[0.1..8, 8..22, 22..55, 55..110]` scaled by `quality`).
2. For each cascade, compute the 8 world-space frustum corners by multiplying NDC corners `[-1,1]^3` with `inverse(proj * view)` and dividing by `w`.
   - Note: avoid degenerate `view` matrices if camera looks straight down.
3. Compute `center = mean(corners)`, build `lightView = lookAt(center + lightDir, center, UP)`.
4. Transform corners into light view space to get `minX, maxX, minY, maxY, minZ, maxZ`.
   - Light looks down `-Z`, so `near = -maxZ`, `far = -minZ`.
   - Pull back near plane (`zMult`, or enable `glEnable(GL_DEPTH_CLAMP)` / vertex shader pancaking `gl_Position.z = max(gl_Position.z, -gl_Position.w)`) so casters behind the camera still cast shadows.
5. Allocate ONE `GL_TEXTURE_2D_ARRAY` (`GL_DEPTH_COMPONENT32F`, `CLAMP_TO_BORDER` with border `{1,1,1,1}`).
   - Render all cascades in one pass via geometry shader `invocations = N` writing `gl_Layer = gl_InvocationID` (or loop N times on OpenGL 3.3 Core if avoiding geometry shader overhead on software GL).
6. **Fragment selection (branchless for 4 cascades)**:
   ```glsl
   vec4 res = step(csmClipSpaceZFar, vec4(depthValue));
   int layer = int(res.x + res.y + res.z + res.w);
   ```
7. **Depth bias scaling**: scale slope bias inversely with cascade far plane distance (larger cascades cover more meters per texel, so they need more bias).
8. **Alpha-cutout foliage shadows**: in the depth pass, discard fragments where `texture(leafAlpha, uv).a < cutoff`.
9. **Stabilization**: snap cascade ortho center to texel grid increments in light space to prevent shadow shimmering when moving the camera.

## 2. Physically Based Bloom (CoD:AW Mip Pyramid)
Replace harsh thresholded Gaussian blur with an **un-thresholded HDR energy-preserving mip pyramid** (`5–6` mips, `GL_R11F_G11F_B10F` for half bandwidth vs `RGBA16F`, `GL_LINEAR`, `GL_CLAMP_TO_EDGE`).

### Pass 1: 13-Tap Downsample (`GL_BLEND` MUST BE `DISABLED`)
```glsl
// Sample pattern around center 'e':
// a - b - c
// - j - k -
// d - e - f
// - l - m -
// g - h - i
vec3 downsample = e * 0.125
                + (a + c + g + i) * 0.03125
                + (b + d + f + h) * 0.0625
                + (j + k + l + m) * 0.125;
downsample = max(downsample, vec3(0.0001)); // Prevents zero-propagation black boxes
```
- **Karis Average on `mipLevel == 0` only** to kill specular fireflies/pulsating subpixels:
  ```glsl
  float KarisAverage(vec3 col) {
      float luma = dot(pow(col, vec3(1.0 / 2.2)), vec3(0.2126, 0.7152, 0.0722)) * 0.25;
      return 1.0 / (1.0 + luma);
  }
  ```
  Weight each of the 5 overlapping 4-texel groups `(a,b,d,e)`, `(b,c,e,f)`, `(d,e,g,h)`, `(e,f,h,i)`, `(j,k,l,m)` by its Karis weight before summing.

### Pass 2: Progressive 3×3 Tent Upsample (`GL_BLEND = ONE, ONE`)
Start at smallest mip `E`, additively blend into `D`, then `D' -> C`, ..., down to `A'`:
```glsl
float x = filterRadius;
float y = filterRadius * aspectRatio; // Prevents stretched bloom on ultrawide/16:9
vec3 upsample = (e * 4.0 + (b + d + f + h) * 2.0 + (a + c + g + i)) * (1.0 / 16.0);
```
- Combine in `post.frag` before ACES Filmic tonemap:
  `color = mix(hdr, bloom, bloomStrength);` where `bloomStrength ∈ [0.03, 0.10]` (subtle, natural glow on neon signs and ritual runes).
- **Important**: Disable `GL_BLEND` before downsampling; restore default `GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA` after upsampling so UI billboards render cleanly.
- Precompute `invSrcResolution` and `aspectRatio` on CPU on resize — never divide per fragment.
