// V50: independent art direction, deterministic world-time lighting.
// Clocks are taken from existing game simulation to preserve save formats.
namespace Art50 {
bool enabled=true;
int forced=-1; // 0 daylight, 1 dusk, 2 night
float daylight=1, twilight=0;
int hour=10,minute=0;
V direction={-.5,.6,-.75};
V baseSun=direction;
bool outdoor(int z){return z==0||z==1||z==3||z==4||z==5||z==8||z==10||z==11||z==12||z==20;}
void sample(int z,float clock){
 daylight=1;twilight=0;hour=10;minute=0;direction=baseSun;
 if(z==21){daylight=.22f;twilight=.65f;direction=norm(V{-.5f,.65f,-.35f});return;}
 if(!enabled||!outdoor(z))return;
 float t=fmodf(mx(clock,0.f)/720.f+7.f/24.f,1.f);
 if(forced>=0)t=forced==0?12.f/24:forced==1?18.f/24:1.f/24;
 hour=int(t*24);minute=int(t*1440)%60;
 float a=(t-.25f)*TAU, altitude=sinf(a);
 daylight=lim((altitude+.13f)/.69f);
 daylight=daylight*daylight*(3-2*daylight);
 twilight=lim(1-fabsf(altitude)/.36f);
 float az=a-PI*.45f;
 direction=norm(V{cosf(az)*.71f,.18f+.77f*fabsf(altitude),sinf(az)*.71f});
}
const char* phase(int z){return !outdoor(z)?"İÇ MEKÂN":hour>=8&&hour<17?"GÜNDÜZ":hour>=5&&hour<8?"ŞAFAK":hour>=17&&hour<20?"ALACAKARANLIK":"GECE";}
const char* district(int z){
 switch(z){case 20:return "KARA YOLU";case 0:return "KUZEY OBASI";case 1:return "BATI PAZARI";case 3:return "KADİM ORMAN";case 8:return "LUXORA / PRİMUS";case 11:return "LUXORA";case 9:case 13:case 14:return "FERRUM NEX";case 10:return "SINIR KAMPI";case 7:return "OMNİS ARŞİVİ";default:return "KARA DUVAR";}
}
}
