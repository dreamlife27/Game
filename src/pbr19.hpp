// Separate compact arrays for realistic original material detail. RGB albedo
// is sRGB; normal xy and roughness are sampled in linear space.
void pbr19(){
 constexpr int width=512;
 for(int i=0;i<2;i++){
  long bytes=0;u8*data=(u8*)readfile(i?"data/pbr19-nr.rgb":"data/pbr19.rgb",&bytes);
  int layers=int(bytes/(width*width*3L));
  if((layers!=63)||bytes!=width*width*layers*3L)fail("PBR atlas");
  u32 t;glGenTextures(1,&t);bind(14+i,t,TA);filter(TA,0x2703,0x2901);
  glPixelStorei(0x0cf5,1);glTexImage3D(TA,0,i?0x8051:Renderer100::albedoFormat(),width,width,layers,0,RGB,UB,data);
  Renderer100::applyAniso(TA);
  glGenerateMipmap(TA);free(data);
 }
}
