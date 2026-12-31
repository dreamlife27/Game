void checks99(bool save){
 // 1. GPU detection for automatic adaptive resolution (940M / Intel HD 520 / llvmpipe).
 expect(Renderer99::needsAdaptive("Intel(R) HD Graphics 520 (SKL GT2)"),"V99 detects Intel HD 520");
 expect(Renderer99::needsAdaptive("NVIDIA GeForce 940M/PCIe/SSE2"),"V99 detects GeForce 940M");
 expect(Renderer99::needsAdaptive("llvmpipe (LLVM 20.1.2)"),"V99 detects llvmpipe");
 expect(!Renderer99::needsAdaptive("NVIDIA GeForce RTX 4070"),"V99 leaves desktop RTX fixed");
 expect(!Renderer99::needsAdaptive("AMD Radeon RX 7800 XT"),"V99 leaves desktop RX fixed");
 expect(!Renderer99::needsAdaptive(nullptr),"V99 handles null renderer string");

 // 2. VRAM-safe shadow and reflection target budgets across all quality tiers.
 int oldQ=quality,oldW=W,oldH=H;bool oldAdapt=Tech33::adaptive;
 Tech33::adaptive=false;W=1280;H=720;
 for(int q=0;q<3;q++){
  quality=q;resize();
  int maxShadow=q==0?1024:q==1?1536:2048;
  expect(shadowMap.w==maxShadow&&shadowMap.h==maxShadow,"V99 shadow map budget");
  expect(mirror.w<=mainView.w/2+1&&mirror.h<=mainView.h/2+1,"V99 mirror budget");
 }

 // 3. Visual captures at the actual drawable size (zero out-of-bounds readback).
 W=oldW;H=oldH;quality=1;resize();
 Slice58::active=false;woodland=false;arena=directRPG=Road::shortcut=false;directMarket=true;
 reset();menu=false;cameraMode=0;positionAt({0,.32f,9.5f});yaw=0;pitch=.04f;camera();
 screen("v99-pazar.ppm",save);

 directMarket=false;woodland=true;reset();decide(0);menu=false;Grove::clean();Living::ensure();
 positionAt(Grove::floor(Grove::camps[0]+Z*6.2f+X*1.6f));yaw=-.28f;pitch=.02f;camera();
 screen("v99-vardun.ppm",save);

 Realm86::testMode=Spirit85::testMode=Age84::testMode=true;
 Spirit85::s.active=0;Spirit85::s.stage[0]=2;Spirit85::s.proof[0]=3;Spirit85::s.favor[0]=80;rpg.material[3]=20;
 positionAt(Realm86::gate());keyDown(8);decide(0);
 screen("v99-alem.ppm",save);
 Realm86::returnWorld(false);

 quality=oldQ;Tech33::adaptive=oldAdapt;resize();
 puts("PASS V99: GPU auto-adaptive detection, shadow/mirror VRAM budgets, vibrant post-FX and scene captures.");
}
