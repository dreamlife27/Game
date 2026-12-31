# PBR Theory & Split-Sum Image-Based Lighting (IBL)

> Primary references: LearnOpenGL PBR Theory, Diffuse Irradiance IBL, Specular IBL (based on Disney Principled BRDF, Epic Games UE4 Split-Sum, and Naty Hoffman's *Physics and Math of Shading*).

## 1. Three Requirements of Physically Based Rendering
1. Microfacet surface model (statistically aligned mirrors controlled by `roughness`).
2. Energy conservation (`kS + kD <= 1.0`; conductors absorb refracted light so `kD = (1.0 - kS) * (1.0 - metallic)`).
3. Physically based BRDF (Cook-Torrance specular + normalized Lambertian diffuse `c / PI`).

## 2. Cook-Torrance BRDF & GLSL Formulas
```glsl
const float PI = 3.14159265359;

float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float denom = (NdotH * NdotH * (a2 - 1.0) + 1.0);
    return a2 / (PI * denom * denom);
}

float GeometrySchlickGGX(float NdotV, float k) {
    return NdotV / (NdotV * (1.0 - k) + k);
}

// Direct: k = (roughness + 1)^2 / 8 | IBL: k = (roughness^2) / 2
float GeometrySmith(vec3 N, vec3 V, vec3 L, float k) {
    return GeometrySchlickGGX(max(dot(N, V), 0.0), k)
         * GeometrySchlickGGX(max(dot(N, L), 0.0), k);
}

vec3 fresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

// Use for IBL so rough dielectrics don't get overly bright grazing rims
vec3 fresnelSchlickRoughness(float cosTheta, vec3 F0, float roughness) {
    return F0 + (max(vec3(1.0 - roughness), F0) - F0)
              * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}
```
- **Halfway vector**: `vec3 H = normalize(V + L);` (use `HdotV` in direct Fresnel).
- **Minimum roughness clamp**: clamp roughness `>= 0.04` (or `0.085` for crisp anti-aliased specular) so point lights don't lose specular lobes completely.
- **Keep `albedo` free of baked lighting/crevice shadows**; put crevice darkening in `AO`.

## 3. Physical Base Reflectivity (`F0`, Linear Space)
| Material | F0 (Linear) | Type |
|---|---|---|
| Water | `(0.02, 0.02, 0.02)` | Dielectric |
| Plastic / Glass (low) | `(0.03, 0.03, 0.03)` | Dielectric |
| Common Dielectric default | `(0.04, 0.04, 0.04)` | Dielectric |
| Glass (high) / Ruby | `(0.08, 0.08, 0.08)` | Dielectric |
| Diamond | `(0.17, 0.17, 0.17)` | Dielectric |
| Iron | `(0.56, 0.57, 0.58)` | Conductor |
| Copper (VERAXIS kam tools) | `(0.95, 0.64, 0.54)` | Conductor |
| Gold | `(1.00, 0.71, 0.29)` | Conductor |
| Aluminium | `(0.91, 0.92, 0.92)` | Conductor |
| Silver | `(0.95, 0.93, 0.88)` | Conductor |

`vec3 F0 = mix(vec3(0.04), albedo, metallic);`

## 4. Diffuse Irradiance IBL
Precompute once per environment/sky state (not per frame):
- Convert equirectangular HDR (`.hdr`) or procedural sky into a `512x512` `GL_RGB16F` cubemap (`envCubemap`).
- Convolve hemisphere around each normal into a `32x32` `GL_RGB16F` `irradianceMap`:
  - Spherical integration over `phi ∈ [0, 2*PI]`, `theta ∈ [0, PI/2]`.
  - Weight each sample by `cos(theta) * sin(theta)` and scale final sum by `PI / nrSamples`.
- Enable `glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);` globally to eliminate face seams.

## 5. Specular IBL (Epic Split-Sum Approximation)
Split specular integral into two precomputed textures:
1. **Prefiltered Environment Map** (`128x128`, 5 mip levels, `GL_RGB16F`, `GL_LINEAR_MIPMAP_LINEAR`):
   - Assume `N = R = V`.
   - Use **Hammersley** low-discrepancy sequence + **GGX importance sampling**.
   - **Prevent bright dots/fireflies** by sampling source cubemap mip level using PDF (Chetan Jags):
     `mipLevel = (roughness == 0.0) ? 0.0 : 0.5 * log2(saSample / saTexel);`
     where `saTexel = 4*PI / (6*res*res)` and `saSample = 1 / (SAMPLE_COUNT * pdf + 0.0001)`.
2. **BRDF Integration LUT** (`512x512`, `GL_RG16F`, `GL_CLAMP_TO_EDGE`):
   - Independent of scene/environment — compute once at engine startup (or bundle offline).
   - Stores Fresnel scale (`r`) and bias (`g`) indexed by `(NdotV, roughness)`. Use `k_IBL = (roughness * roughness) / 2.0`.

Final indirect ambient combination:
```glsl
vec3 F = fresnelSchlickRoughness(max(dot(N, V), 0.0), F0, roughness);
vec3 kD = (1.0 - F) * (1.0 - metallic);
vec3 diffuse = texture(irradianceMap, N).rgb * albedo;
vec3 prefiltered = textureLod(prefilterMap, reflect(-V, N), roughness * MAX_REFLECTION_LOD).rgb;
vec2 brdf = texture(brdfLUT, vec2(max(dot(N, V), 0.0), roughness)).rg;
vec3 specular = prefiltered * (F * brdf.x + brdf.y);
vec3 ambient = (kD * diffuse + specular) * ao;
```

## 6. VERAXIS Application Notes
- Replace `scene.frag`'s static ambient fill with **per-zone irradiance + prefiltered sky cubemap** (Vardün forest sky, Vapora neon night, Kırık Hafıza twilight spirit plane).
- **Enemy readability fix (`realm86_draw.hpp`)**: add subtle grazing Fresnel rim (`pow(1.0 - max(dot(N, V), 0.0), 3.0) * rimTint`) + emissive chest/eye core veins on spirit guardians so they never crush to black silhouettes against basalt floor.
