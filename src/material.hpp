// Build a seamless albedo / slope field from the packed diffuse atlas.
void uploadSkin(int unit,const char*name,int w,int h){
 long n;u8*data=(u8*)readfile(name,&n);if(n!=long(w*h*3))fail(name);
 u32 t;glGenTextures(1,&t);bind(unit,t);filter(T2,0x2703);
 glPixelStorei(0x0cf5,1);glTexImage2D(T2,0,0x8c41,w,h,0,RGB,UB,data);glGenerateMipmap(T2);free(data);
}
void surfaceAtlas(){
 long bytes;u8*src=(u8*)readfile("data/details.rgb",&bytes);
 if(bytes!=1254L*1254*3)fail("details.rgb");
 const int n=576,pixels=n*n,sz=pixels*4*3;
 u8*rgb=(u8*)malloc(sz),*data=(u8*)malloc(sz);
 for(int k=0;k<4;k++){
  auto pix=[&](int x,int y){return 3*(k*pixels+((y+n)%n)*n+(x+n)%n);};
  auto sample=[&](int x,int y,int c){return float(src[3*((k/2*627+5+y)*1254+k%2*627+5+x)+c]);};
  for(int y=0;y<n;y++)for(int x=0;x<n;x++){
   float a=lim(x/38.f),b=lim(y/38.f);
   for(int c=0;c<3;c++){
    auto row=[&](int j){return x<38?lerp(sample(n+x,j,c),sample(x,j,c),a):sample(x,j,c);};
    rgb[pix(x,y)+c]=y<38?lerp(row(n+y),row(y),b):row(y);
   }
  }
  auto h=[&](int x,int y){int p=pix(x,y);return .35f*rgb[p]+.5f*rgb[p+1]+.15f*rgb[p+2];};
  for(int y=0;y<n;y++)for(int x=0;x<n;x++){
   int p=pix(x,y);
   data[p]=lim(127+(h(x-1,y)-h(x+1,y))*1.25,2,253);
   data[p+1]=lim(127+(h(x,y-1)-h(x,y+1))*1.25,2,253);
   data[p+2]=lim(176-h(x,y)*.39f,30,222);
  }
 }
 for(int i=0;i<2;i++){
  u32 t;glGenTextures(1,&t);bind(8+i,t,TA);filter(TA,0x2703,0x2901);
  glTexImage3D(TA,0,i?0x8051:Renderer100::albedoFormat(),n,n,4,0,RGB,UB,i?data:rgb);Renderer100::applyAniso(TA);glGenerateMipmap(TA);
 }
 free(data);free(rgb);free(src);
 uploadSkin(10,"data/faces.rgb",1536,1024);
}
