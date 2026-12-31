// Split into separate GL layers before making mips. Avoids colour bleeding from adjacent cloth.
void weave(){
 constexpr const char *files[]={"data/mantle.rgb","data/brush.rgb","data/kam.rgb","data/tempera.rgb","data/sokak.rgb"};
 const int n=618,N=n*n*3,layers=4*int(sizeof(files)/sizeof(files[0]));
 u8*buf=(u8*)malloc(layers*N),*bump=(u8*)malloc(layers*N);
 if(!buf||!bump)fail("Atlas");
 for(int f=0;4*f<layers;f++){
  long bytes;u8*src=(u8*)readfile(files[f],&bytes);
  if(bytes!=1254*1254*3)fail("Atlas");
  for(int k=0;k<4;k++){
   u8*d=buf+(k+4*f)*N,*b=bump+(k+4*f)*N;
   for(int j=0;j<n;j++)memcpy(d+3*n*j,src+3*((k/2*627+4+j)*1254+k%2*627+4),3*n);
   auto h=[&](int x,int y){u8*p=d+3*(int(lim(y,0,n-1))*n+int(lim(x,0,n-1)));return .32f*p[0]+.55f*p[1]+.13f*p[2];};
   for(int j=0;j<n;j++)for(int i=0;i<n;i++){
    int p=3*(j*n+i);
    if(f>=3){
     // A wider slope on painted layers follows the brush rather than canvas noise.
     b[p]=lim(128+.67f*(h(i-2,j)-h(i+2,j))+.37f*(h(i-6,j)-h(i+6,j)),44,212);
     b[p+1]=lim(128+.67f*(h(i,j-2)-h(i,j+2))+.37f*(h(i,j-6)-h(i,j+6)),44,212);
     b[p+2]=lim(232-.59f*h(i,j),88,230);
     continue;
    }
    b[p]=lim(128+(h(i-1,j)-h(i+1,j))*.87f+(h(i-3,j)-h(i+3,j))*.32f,18,238);
    b[p+1]=lim(128+(h(i,j-1)-h(i,j+1))*.87f+(h(i,j-3)-h(i,j+3))*.32f,18,238);
    b[p+2]=lim(202-.69f*h(i,j),62,223);
   }
  }
  free(src);
 }
 for(int i=0;i<2;i++){
  u32 t;glGenTextures(1,&t);bind(11+i,t,TA);filter(TA,0x2703,0x8370);
  glTexImage3D(TA,0,i?0x8051:Renderer100::albedoFormat(),n,n,layers,0,RGB,UB,i?bump:buf);Renderer100::applyAniso(TA);glGenerateMipmap(TA);
 }
 free(bump);free(buf);
}
