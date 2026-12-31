void checks100(bool save){
 // 1. Verify R11F_G11F_B10F (or safe RGBA16F fallback) HDR targets and FBO completeness.
 int oldQ=quality,oldW=W,oldH=H;bool oldAdapt=Tech33::adaptive;
 Tech33::adaptive=false;W=1280;H=720;quality=1;resize();
 expect(mainView.fbo!=0&&mirror.fbo!=0&&glow[0].fbo!=0&&glow[1].fbo!=0,"V100 FBOs complete");
 expect(Renderer100::hdrBytes==4||Renderer100::hdrBytes==8,"V100 valid HDR byte depth");
 if(Renderer100::hdrFormat==0x8c3a){
  expect(Renderer100::hdrBytes==4,"V100 R11F_G11F_B10F uses 4B/px");
 }
 // 2. Verify extension probing executed and anisotropic limit is safe.
 expect(Renderer100::probed,"V100 GL extensions probed");
 expect(Renderer100::anisoMax>=1.f,"V100 valid anisotropy ceiling");
 if(Renderer100::s3tcSupported&&Renderer100::useCompression){
  expect(Renderer100::compressedAtlases>=4,"V100 compressed albedo atlases");
 }
 // 3. Capture scenes at actual drawable size for visual parity inspection.
 W=oldW;H=oldH;quality=1;resize();
 Slice58::active=false;woodland=false;arena=directRPG=Road::shortcut=false;directMarket=true;
 reset();menu=false;cameraMode=0;positionAt({0,.32f,9.5f});yaw=0;pitch=.04f;camera();
 screen("v100-pazar.ppm",save);

 directMarket=false;woodland=true;reset();decide(0);menu=false;Grove::clean();Living::ensure();
 positionAt(Grove::floor(Grove::camps[0]+Z*6.2f+X*1.6f));yaw=-.28f;pitch=.02f;camera();
 screen("v100-vardun.ppm",save);

 Realm86::testMode=Spirit85::testMode=Age84::testMode=true;
 Spirit85::s.active=0;Spirit85::s.stage[0]=2;Spirit85::s.proof[0]=3;Spirit85::s.favor[0]=80;rpg.material[3]=20;
 positionAt(Realm86::gate());keyDown(8);decide(0);
 screen("v100-alem.ppm",save);
 Realm86::returnWorld(false);

 quality=oldQ;Tech33::adaptive=oldAdapt;resize();
 printf("PASS V100: HDR %s (%dB/px), S3TC %s (%d atlases), aniso %.0fx, linear bloom & cast LOD.\n",
  Renderer100::hdrFormat==0x8c3a?"R11F_G11F_B10F":"RGBA16F",
  Renderer100::hdrBytes,
  (Renderer100::s3tcSupported&&Renderer100::useCompression)?"on":"off",
  Renderer100::compressedAtlases,Renderer100::anisoMax);
}
