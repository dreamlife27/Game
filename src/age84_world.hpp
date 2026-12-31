namespace Age84 {
struct Tool{const char*name,*effect;float min,max,cost,cd;int mat[4];V color;};
const Tool tools[instruments]={
 {"Kam davulu","Canlı ritim: kalkan, zayıflatma, darbe, Kara Duvar yankı dostu.",0,8,6,0,{1,1,0,1},{.28f,2.4f,1.5f}},
 {"Ağız kopuzu","Yalnız uzak: zihin bulanması, saldırıyı şaşırtır.",9,20,18,8,{1,2,1,1},{1.3f,.45f,3.2f}},
 {"Bakır yüzlü ayna","Orta mesafe: işaretler ve savunmayı zayıflatır.",2,10,14,6,{0,3,1,1},{3.2f,1.8f,.3f}},
 {"Ruh çıngırağı","Yakın alan: birden fazla hedefi sarsar ve keser.",0,5,16,7,{1,2,0,2},{1.5f,2.2f,.38f}},
 {"Tören asası","Orta mesafe: yönlü ruh darbesi ve geri itme.",2,13,22,5,{2,1,2,1},{.3f,2.5f,2.9f}},
 {"Kök kamçısı","Yakın: çekme ve yavaşlatma, mesafeyi kapatır.",0,6,14,6,{3,1,0,1},{.75f,2.8f,.35f}},
 {"Tütsü kabı","Yakın alan: koruma ve kısa süreli zihin baskısı.",0,5,20,12,{2,1,1,2},{.9f,1.7f,3.1f}},
 {"Kemik tılsımı","Kendine şifa ve geçici hasar direnci.",0,0,25,15,{2,0,1,3},{2.4f,2.7f,1.2f}},
 {"Ruh maskesi","Orta: saldırı korkusu ve zayıflık, bedeli yüksek.",3,11,28,12,{2,2,1,3},{3.1f,.3f,1.4f}},
 {"Mühür taşı","Uzak: noktasal mühür, hasar ve hareket kesme.",7,17,24,10,{0,2,3,2},{.45f,1.3f,3.5f}}
};
int rank(){return story.path>=0?s.mastery[route()]:0;}
int specialization(){return story.path>=0?s.branch[route()]:-1;}
float damageScale(){return enabled()&&specialization()==0?1.f+.07f*rank():1.f;}
float resist(){return enabled()? (ward>0?.78f:1.f)*(specialization()==1?1.f-.035f*rank():1.f):1.f;}
float implantScale(){return enabled()?1.f+.10f*s.implant:1.f;}
float implantCooldown(){return enabled()?1.f-.08f*s.implant:1.f;}
int risk(int f){if(!enabled())return 0;for(int t=0;t<9;t++)if((s.owner[t]==f||Polity23::townFaction(t)==f)&&s.tension[t]>=65)return 1;return 0;}
int tariff(int t){return enabled()?(s.tension[t]>=75?2:s.tension[t]>=50?1:0):0;}
const char* memoryLabel(int id){int n=s.memory[id]+s.rumor[id];return n>=7?"sadık":n>=3?"olumlu":n<=-7?"düşman":n<=-3?"kuşkulu":"nötr";}
void remember(int id,int value){
 if(!enabled()||id<0||id>=108)return;
 s.memory[id]=std::clamp(int(s.memory[id])+value,-10,10);
 if(Life75::accessible(id)){int p=Life75::peer(id);if(p!=id&&p>=0&&p<108){int before=s.rumor[p];s.rumor[p]=std::clamp(before+(value>0?1:-1),-10,10);if(before!=s.rumor[p])s.rumors++;}}
}
void witnessed(int faction){
 if(!enabled())return;
 for(int i=0;i<108;i++)if(Life75::accessible(i)&&Life75::town(i)>=0&&Polity23::townFaction(Life75::town(i))==faction&&dxz(hero,Life75::actor(i))<4.4f){V end;if(shotClear(hero+Y,Life75::actor(i)+Y,end))remember(i,-2);}
}
void onTalk(int id){
 if(!enabled())return;
 auto &j=s.job;
 if(j.town>=0&&j.kind==2&&id==j.witness&&Life75::beside(id)&&Life75::trust(id)>=2&&s.memory[id]+s.rumor[id]>=-3&&Society::s.tick<=j.due){j.proof=1;checkpoint();message("Arabuluculuk tanıklığı kaydedildi.",3);}
}
void advance(){
 if(!enabled())return;
 int now=Society::s.tick;if(now<=s.last)return;
 int steps=std::min(8,now-s.last);s.last=now;
 if(s.job.town>=0&&now>s.job.due){s.expired++;s.job=Contract{};message("Yerel görev süresi doldu.",3);}
 for(int t=0;t<9;t++){
  int f=s.owner[t],r=-1,score=0;
  for(int k=0;k<9;k++)if(k!=f){int a=-Polity23::s.diplomacy[f][k]+(Polity23::s.power[k]-Polity23::s.power[f])/3;if(a>score){score=a;r=k;}}
  s.rival[t]=r<0?f:r;
  int goal=std::clamp((r>=0?score:0)+World76::s.stress[t]/3-(Society::s.town[t].rep>0?Society::s.town[t].rep:0),0,100);
  int old=s.tension[t];s.tension[t]=std::clamp(old+std::clamp(goal-old,-5*steps,5*steps),0,100);
  if(r>=0&&s.tension[t]>=75&&Polity23::s.diplomacy[f][r]<=-45){
   if(old<75)s.conflict[t]++;
   int cut=std::min(steps,Society::s.town[t].stock[1]);Society::s.town[t].stock[1]-=cut;
   Polity23::s.supply[f]=std::max(0,Polity23::s.supply[f]-cut);
   int lead=Polity23::s.power[r]-Polity23::s.power[f];
   s.influence[t]=std::clamp(int(s.influence[t])+(lead>=10?steps*5:-steps*3),0,100);
   if(s.influence[t]>=100){s.owner[t]=r;s.influence[t]=0;s.tension[t]=45;Polity23::bond(f,r,-3);message("Bir yerleşimde siyasi nüfuz el değiştirdi.",4);}
  }else s.influence[t]=std::max(0,int(s.influence[t])-steps*4);
 }
 // One-hop rumor diffusion, bounded and ordered; no global all-pairs processing.
 for(int i=0;i<108;i++)if(s.rumor[i]&&((i+now)%11==0))s.rumor[i]+=s.rumor[i]>0?-1:1;
}
int here(){return World76::desk();}
Contract offer(int t){
 if(t<0||t>=9||Society::s.tick<s.ready[t])return {};
 int item=0;for(int i=1;i<4;i++)if(Society::s.town[t].stock[i]<Society::s.town[t].stock[item])item=i;
 int kind=s.tension[t]>=60?2:World76::s.stress[t]>=40?0:1,w=-1;
 if(kind==2){for(int i=0;i<108;i++)if(Life75::accessible(i)&&Life75::town(i)==t&&Life75::trust(i)>=2&&s.memory[i]+s.rumor[i]>=-3){w=i;break;}if(w<0)kind=0;}
 return {t,kind,item,kind==2?1:kind==1?2:3,Society::s.tick+8,w,0};
}
const char* jobName(int k){return k==0?"Kıtlık yardımı":k==1?"Altyapı onarımı":"Arabuluculuk";}
bool accept(){int t=here();if(s.job.town>=0||t<0||!Polity23::tradeAllowed(t))return false;auto c=offer(t);if(c.town<0)return false;s.job=c;s.ready[t]=Society::s.tick+10;checkpoint();return true;}
bool complete(){
 auto j=s.job;int t=here();if(j.town<0||t!=j.town||Society::s.tick>j.due||!Polity23::tradeAllowed(t))return false;
 auto &cash=Relic::s.town[t].treasury;int pay=8+j.qty*2;if(cash<pay)return false;
 if(j.kind==2){if(!j.proof)return false;}else if(rpg.material[j.item]<j.qty||(j.kind==0&&Society::s.town[t].stock[j.item]+j.qty>30))return false;
 if(j.kind!=2){rpg.material[j.item]-=j.qty;if(j.kind==0)Society::s.town[t].stock[j.item]+=j.qty;else Polity23::s.supply[s.owner[t]]=std::min(100,Polity23::s.supply[s.owner[t]]+5);}
 else {int f=s.owner[t],r=s.rival[t];if(r!=f)Polity23::bond(f,r,3);s.tension[t]=std::max(0,int(s.tension[t])-12);remember(j.witness,2);}
 cash-=pay;g.vk+=pay;g.gxp+=4;Society::reputation(t,2);Polity23::change(Polity23::townFaction(t),1);s.completed++;s.job=Contract{};checkpoint();return true;
}
bool craft(int i){
 int t=here();if(t<0||i<0||i>=instruments||s.grade[i]>=3||!Polity23::tradeAllowed(t))return false;
 int level=s.grade[i]+1,fee=4+level*3;auto &cash=Relic::s.town[t].treasury;if(g.vk<fee||cash+fee>240)return false;
 for(int m=0;m<4;m++)if(rpg.material[m]<tools[i].mat[m]*level)return false;
 for(int m=0;m<4;m++)rpg.material[m]-=tools[i].mat[m]*level;
 g.vk-=fee;cash+=fee;s.grade[i]=level;s.selected=i;checkpoint();return true;
}
bool train(int b){
 if(story.path<0||here()<0||b<0||b>1)return false;
 int r=route(),level=s.mastery[r]+1;
 if(level>3||(s.branch[r]>=0&&s.branch[r]!=b)||g.yp[r]<level*4||rpg.material[3]<level)return false;
 g.yp[r]-=level*4;rpg.material[3]-=level;s.branch[r]=b;s.mastery[r]=level;checkpoint();return true;
}
bool calibrate(){
 int t=here();int level=s.implant+1;if(t<0||!Polity23::tradeAllowed(t)||level>3||g.vk<8*level||rpg.material[2]<level*2||Relic::s.town[t].treasury+8*level>240)return false;
 g.vk-=8*level;Relic::s.town[t].treasury+=8*level;rpg.material[2]-=level*2;s.implant=level;checkpoint();return true;
}
bool smuggle(){
 // Fictional exchange at existing Obscura workshop; finite local inventory and treasury.
 int t=here(),f=t<0?-1:Polity23::townFaction(t);
 if(f!=Polity23::Obscura||Society::s.tick<s.ready[t]||g.vk<12||Society::s.town[t].stock[3]<2||Relic::s.town[t].treasury>228||rpg.material[3]>97)return false;
 bool embargo=false;for(int k=0;k<9;k++)if(k!=f&&Polity23::s.diplomacy[f][k]<=-45)embargo=true;
 if(!embargo)return false;
 g.vk-=12;Relic::s.town[t].treasury+=12;Society::s.town[t].stock[3]-=2;rpg.material[3]+=2;s.smuggled++;s.ready[t]=Society::s.tick+4;Stealth77::record(f,15);checkpoint();return true;
}
bool marker(V& p){
 auto j=s.job;if(j.town<0||Border74::active()||inFight()||Chronicle49::projection())return false;
 if(j.kind==2&&!j.proof){if(!Life75::accessible(j.witness))return false;p=Life75::actor(j.witness);return true;}
 if(zone==1&&j.town==3){p=City59::residents[0].work;return true;}
 if(zone!=3||Grove::field()!=(j.town>=3))return false;
 p=Living::bench(j.town>=3?j.town-3:j.town);return true;
}
const char* targetLabel(){return s.job.kind==2&&!s.job.proof?"Arabulucu tanığı":"Yerel görev tezgâhı";}
void open(int p){if(p==ritualPage)selection=s.selected;if(p==worldPage){int t=here();if(t>=0)region=t;}openPage(p);}
Speech line(){
 static char title[130],body[560],a[120],b[120],c[120];
 if(page==ritualPage){int i=selection;auto &t=tools[i];int q=s.grade[i],n=q+1;snprintf(title,sizeof(title),"%s / %d-III",t.name,q);
  snprintf(body,sizeof(body),"%s Menzil %.0f–%.0f m, enerji %.0f%s. Üretim seviyesi %d: Lif %d, Hurda %d, Hücre %d, Yankı %d, %d VK. Savaşta 0, davulda ardından 1–4.",t.effect,t.min,t.max,t.cost,i==0?" / nota":"",n,t.mat[0]*n,t.mat[1]*n,t.mat[2]*n,t.mat[3]*n,4+n*3);
  snprintf(a,sizeof(a),"%s",q?"Kuşan":"Önce üret");snprintf(b,sizeof(b),"%s",q>=3?"En yüksek kalite":q?"Kalite yükselt":"Üret");
  return {-1,title,body,a,b,"Sonraki eşya","Kapat"};}
 if(page==developPage){int r=story.path>=0?route():0,n=s.mastery[r]+1;const char* names[3][2]={{"Akım ustası","Koruyucu röle"},{"Ruh çağırıcı","Kök muhafızı"},{"Veri kırıcı","Bellek muhafızı"}};
  snprintf(title,sizeof(title),"%s / Uzmanlaşma",Grove::routeName[r]);snprintf(body,sizeof(body),"Seviye %d/3, kol %s. Sonraki: %d yol puanı + %d Yankı. Saldırı kolu ritüel hasarını; koruma kolu direnci ve süreyi artırır. İmplant kalibrasyonu %d/3: sonraki %d VK / %d Hücre; 2–3. düzeyde metal kol, nefes artışı, ek tarama ve aşınma.",s.mastery[r],s.branch[r]<0?"seçilmedi":names[r][s.branch[r]],n*4,n,s.implant,(s.implant+1)*8,(s.implant+1)*2);
  snprintf(a,sizeof(a),"%s",names[r][0]);snprintf(b,sizeof(b),"%s",names[r][1]);return {-1,title,body,a,b,"İmplant kalibrasyonu","Geri dön"};}
 if(page==missionPage){auto j=s.job.town>=0?s.job:offer(here());if(j.town<0)return {-1,"Yerel görevler","Yakında uygun tezgâh ve yeni görev yok.","Geri dön"};
  snprintf(title,sizeof(title),"%s / %s",Living::townName(j.town),jobName(j.kind));snprintf(body,sizeof(body),"Süre: %d ekonomi adımı. %s %s. Ödül %d VK yerel kasadan. Başarı %d, süresi dolan %d.",std::max(0,j.due-Society::s.tick),j.kind==2?"Tanık:": "Gerekli malzeme:",j.kind==2?Life75::name(j.witness):Artisan::materialNames[j.item],8+j.qty*2,s.completed,s.expired);
  if(j.kind!=2){size_t p=strlen(body);snprintf(body+p,sizeof(body)-p," İhtiyaç %d; çanta %d.",j.qty,rpg.material[j.item]);}
  return {-1,title,body,s.job.town>=0?"Görevi teslim et":"Kabul et","Geri dön"};}
 int t=region;snprintf(title,sizeof(title),"%s / Dünya dengesi",Living::townName(t));
 snprintf(body,sizeof(body),"Nüfuz: %s. Rakip: %s. Gerginlik %d/100; nüfuz kayması %d/100; kriz %d. Dedikodu aktarımları %d. Yerel görev %d. 75 gerilimde düşman baskını riski var. Teslimat gerilimi azaltır. 40 diplomasi ittifak koruması sağlar.",Polity23::names[s.owner[t]],Polity23::names[s.rival[t]],s.tension[t],s.influence[t],s.conflict[t],s.rumors,s.completed);
 return {-1,title,body,"Yerel görevler","Sonraki yerleşim","Uzmanlaşma / implant","Kayıt dışı takas / 12 VK"};
}
bool choose(int n){
 if(!owned(page))return false;int p=page;
 if(p==ritualPage){if(n==0&&s.grade[selection]){s.selected=selection;checkpoint();openPage(0);return true;}if(n==1){if(!craft(selection)){message("Atölye, malzeme, VK veya kalite koşulu eksik.",3);openPage(0);return true;}}if(n==2)selection=(selection+1)%instruments;if(n==3){openPage(0);return true;}return true;}
 if(p==worldPage){if(n==0)openPage(missionPage);else if(n==1)region=(region+1)%9;else if(n==2)openPage(developPage);else if(n==3){openPage(0);message(smuggle()?"Kayıt dışı takas tamam / +15 aranma.":"Obscura tezgâhı, ambargo, stok ve 12 VK gerekir.",4);}return true;}
 if(p==missionPage){if(n==1){openPage(worldPage);return true;}bool ok=s.job.town>=0?complete():accept();openPage(0);message(ok?"Yerel görev kaydı güncellendi.":"Görev koşulları karşılanmadı.",3);return true;}
 if(p==developPage){if(n==3){openPage(worldPage);return true;}bool ok=n==2?calibrate():train(n);openPage(0);message(ok?"Uzmanlaşma güncellendi.":"Atölye, puan, malzeme veya yol koşulu eksik.",3);return true;}return false;
}
}
