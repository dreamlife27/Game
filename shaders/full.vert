#version 330 core
out vec2 tc;
void main(){
 tc=vec2((gl_VertexID<<1)&2,gl_VertexID&2);
 gl_Position=vec4(2.*tc-1.,1.,1.);
}
