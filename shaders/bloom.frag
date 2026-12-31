#version 330 core
in vec2 tc;
out vec4 outCol;
uniform sampler2D source;
uniform vec2 stepUV;
uniform int pass;
void main(){
 vec3 c=vec3(0.);
 if(pass==0){
  for(int x=-1;x<=1;x+=2)for(int y=-1;y<=1;y+=2){
   vec3 l=texture(source,tc+vec2(x,y)*stepUV).rgb;
   c+=.25*max(l-.77,vec3(0.));
  }
 }else{
  for(int i=-5;i<=5;i++)c+=texture(source,tc+float(i)*stepUV).rgb*exp(-.098*float(i*i))*.18;
 }
 outCol=vec4(c,1.);
}
