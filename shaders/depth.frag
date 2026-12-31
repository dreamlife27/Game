#version 330 core
flat in int mat;
uniform float opened;
in vec2 uv;uniform sampler2D leaves;
void main(){if(mat==48&&texture(leaves,uv).r<.36)discard;if(mat==27&&opened<.85)discard;}
