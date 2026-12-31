// Compare the actual color buffer with and without material color and slope layers.
// Hold pose, elapsed time, camera, world and HUD fixed across each comparison.
void pigmentChecks(bool save){
 reset();camera();showHUD=false;
 bool color=showColor,normal=showMap;
 float oldTime=elapsed;elapsed=3;
 int ww=W/2,hh=H/2,bytes=ww*hh*3;
 auto read=[&](u8*img){
  shadowDirty=true;render();checkGL();
  glPixelStorei(0x0d05,1);glReadPixels(W/4,H/4,ww,hh,RGB,UB,img);checkGL();
 };
 u8 *a=(u8*)malloc(bytes),*b=(u8*)malloc(bytes);
 if(!a||!b)fail("Test görüntüsü");
 for(int pose=0;pose<2;pose++){
  if(pose)keyDown(6);
  showColor=showMap=true;read(a);
  if(save)capture(pose?"son13.ppm":"camp13.ppm");
  for(int which=0;which<2;which++){
   showColor=which!=0;showMap=which==0;read(b);
   int count=0;
   for(int i=0;i<bytes;i++)if(abs(int(a[i])-int(b[i]))>=2)count++;
   printf("V13 | %s %s : %d / %d\n",pose?"portrait":"camp",which?"normals":"textures",count,bytes);
   expect(count>bytes/(which?2000:50),"Renk veya normal haritası çizime ulaşmadı");
  }
 }
 free(a);free(b);keyDown(6);
 showColor=color;showMap=normal;elapsed=oldTime;showHUD=true;
 reset();puts("PASS | V13 on/off material renders, camp + portrait");
}
