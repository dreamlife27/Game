#version 330 core
layout(location=0) in vec3 position;
layout(location=1) in vec3 color;
layout(location=2) in float opacity;
uniform mat4 vp;
out vec3 tint;out float a;
void main(){gl_Position=vp*vec4(position,1.);tint=color;a=opacity;}
