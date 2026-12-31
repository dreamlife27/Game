#version 330 core
in vec3 tint;in float a;out vec4 outCol;
void main(){outCol=vec4(tint,a);}
