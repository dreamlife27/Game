#version 330 core
layout(location=0) in vec2 p;
layout(location=1) in vec3 uv;
layout(location=2) in vec4 color;
uniform vec2 screen;
out vec4 c;
out vec3 coord;
void main(){
 vec2 xy=vec2(p.x,screen.y-p.y);
 gl_Position=vec4(2.*xy/screen-1.,0.,1.);
 c=color;coord=uv;
}
