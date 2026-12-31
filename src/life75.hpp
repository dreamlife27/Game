#include "life75_data.hpp"
namespace Life75 {
bool validID(int id){return id>=0&&id<count;}
int region(int id){return id<42?0:id<102?1:2;}
const char* regionName(int id){return region(id)==0?"Vardün":region(id)==1?"Vapora kırsalı":"Vapora Batı Pazarı";}
int local(int id){return id<42?id:id<102?id-42:id-102;}
const char* name(int id){if(!validID(id))return "";return id>=102?City59::residents[id-102].name:Living::residentNameFor(id>=42,local(id));}
const char* bio(int id){return validID(id)?stories[id].past:"";}
const char* title(int id){return validID(id)?stories[id].title:"";}
int trust(int id){return id>=102?s.cityTrust[id-102]:Society::s.trust[id];}
void addTrust(int id,int amount){
 if(id>=102)s.cityTrust[id-102]=std::clamp(trust(id)+amount,0,10);
 else Society::s.trust[id]=std::clamp(trust(id)+amount,0,10);
}
bool accessible(int id){
 if(!validID(id)||inFight()||Border74::active()||Chronicle49::projection())return false;
 if(region(id)==2)return zone==1&&!Evac25::visiting();
 if(zone!=3||Grove::field()!=(region(id)==1))return false;
 Living::ensure();return local(id)<int(Living::people.size());
}
V actor(int id){return id>=102?City59::sample(local(id),Grove::w.seconds).p:Living::sample(local(id),Grove::w.seconds).p;}
bool beside(int id){return accessible(id)&&dxz(hero,actor(id))<2.35f;}
int town(int id){
 if(id>=102)return City59::town;
 auto &r=Living::people[local(id)];
 return r.hub<Living::settlements()?Society::townID(Grove::field(),r.hub):Living::nearestTown(Living::center(r.hub));
}
int peer(int id){
 if(id>=102){const int peers[]={105,104,103,102,102,105};return peers[local(id)];}
 int k=local(id),n=int(Living::people.size()),p=Living::people[k].partner;
 if(p<0){for(int i=1;i<n;i++){int q=(k+i)%n;if(Living::people[q].hub==Living::people[k].hub){p=q;break;}}}
 if(p<0)p=(k+1)%n;
 return (id>=42?42:0)+p;
}
V objectAt(int id){
 auto &d=stories[id];
 if(d.kind==1)return actor(peer(id));
 if(d.kind==2)return actor(id);
 if(id>=102)return d.kind==3?City59::residents[local(id)].work:City59::residents[local(id)].rest;
 auto &r=Living::people[local(id)];
 return r.stop[d.kind==3?0:3];
}
bool marker(V& out){
 int id=s.track;
 if(!accessible(id)||!validID(id))return false;
 if(s.stage[id]==2)out=objectAt(id);
 else if(s.stage[id]==3)out=actor(id);
 else return false;
 return true;
}
const char* targetLabel(){
 int id=s.track;if(!validID(id))return "";
 return s.stage[id]==3?name(id):stories[id].object;
}
int near(){
 int id=s.track;V p;
 if(!marker(p)||s.stage[id]!=2||stories[id].kind==2)return -1;
 return dxz(hero,p)<1.50f?object:-1;
}
const char* prompt(){return validID(s.track)?stories[s.track].object:"Kişisel görev";}
void interact(){if(near()!=object)return;selected=s.track;openPage(fieldPage);}
void open(int id){
 if(!beside(id)){message("Önce kişiye yaklaş.",2);return;}
 selected=id;Age84::onTalk(id);
 if(!s.stage[id]){s.stage[id]=1;checkpoint();}
 openPage(profile);
}
int nextKnown(int from,int step){
 for(int i=1;i<=count;i++){int k=(from+i*step+count*2)%count;if(s.stage[k])return k;}
 return -1;
}
void openJournal(){
 bookID=validID(s.track)?s.track:nextKnown(-1,1);
 openPage(journalPage);
}
const char* stageName(int v){static const char* n[]={"Tanışılmadı","Teklif","Görev sürüyor","Geri dön","Kişisel çözüm","Topluluk çözümü"};return n[std::clamp(v,0,5)];}
const char* relation(int id){int t=trust(id);return t>=7?"Dost":t>=3?"Güveniyor":t>0?"Tanıdık":"Yabancı";}
int reward(int id,bool communal){
 int t=town(id);int n=communal?5:9;if(Age84::enabled()){int attitude=Age84::s.memory[id]+Age84::s.rumor[id];n+=attitude>=3?2:attitude<=-3?-2:0;}return std::min(Relic::s.town[t].treasury,n);
}
Speech line(){
 static char head[128],body[460],a[120],b[120],c[120];
 if(page==journalPage){
  int done=0,active=0,known=0;for(auto n:s.stage){known+=n>0;done+=n>=4;active+=n==2||n==3;}
  if(!validID(bookID)){snprintf(body,sizeof(body),"Tanıştığın insanların öyküleri burada görünür. NPC'nin meslek menüsünden kişisel sohbeti aç. Toplam %d kayıt.",count);return {-1,"İNSANLAR / GÜNLÜK",body,"Kapat"};}
  int id=bookID;snprintf(head,sizeof(head),"%s / %s",name(id),title(id));
  snprintf(body,sizeof(body),"%s · %s · %s. %s. Tanışılan %d/%d · Etkin %d · Tamamlanan %d.",regionName(id),stageName(s.stage[id]),relation(id),s.stage[id]==2?stories[id].need:s.stage[id]==3?"Görevi veren kişiye dön.":stories[id].past,known,count,active,done);
  snprintf(c,sizeof(c),"%s",s.track==id?"Takibi bırak":s.stage[id]==2||s.stage[id]==3?"Bu görevi takip et":"Takip için görevi kabul et");
  return {-1,head,body,"Sonraki kayıt","Önceki kayıt",c,"Kapat"};
 }
 if(!validID(selected))return {-1,"İnsanlar","Kişi bulunamadı.","Kapat"};
 int id=selected;auto &d=stories[id];int st=s.stage[id];
 snprintf(head,sizeof(head),"%s / %s",name(id),d.title);
 if(page==fieldPage){
  if(d.kind==1){snprintf(body,sizeof(body),"%s: Bu konuyu biliyorum. %s'nin anlattıklarını doğruluyorum. Kararı onunla konuş; sözümü saklaman önemli.",name(peer(id)),name(id));return {-1,head,body,"Tanıklığı kaydet","Ayrıl"};}
  if(d.kind==3){snprintf(body,sizeof(body),"%s arızalı. %d %s ile onarabilirsin; çantanda %d var. Onarım mevcut malzemeyi tüketir.",d.object,d.qty,Artisan::materialNames[d.item],rpg.material[d.item]);return {-1,head,body,"Onar","Ayrıl"};}
  snprintf(body,sizeof(body),"%s burada. Üzerindeki kişisel izler %s'nin anlattıklarını doğruluyor.",d.object,name(id));return {-1,head,body,"Emaneti al","Ayrıl"};
 }
 if(st<=1){snprintf(body,sizeof(body),"%s%s %s",Implant30::reaction(trust(id)),d.past,d.need);return {-1,head,body,"Yardım edeceğim","Sonra konuşalım","Kapat"};}
 if(st==2){
  if(d.kind==2){snprintf(body,sizeof(body),"%s İhtiyaç: %d %s; sende %d. Teslim, yerel depoya gider.",d.need,d.qty,Artisan::materialNames[d.item],rpg.material[d.item]);return {-1,head,body,"Malzemeyi teslim et","Görevi takip et","Kapat"};}
  snprintf(body,sizeof(body),"%s %s%s",d.need,d.kind==1?"Tanık: ":"Hedef: ",d.kind==1?name(peer(id)):d.object);
  return {-1,head,body,"Görevi takip et","Kapat"};
 }
 if(st==3){
  snprintf(body,sizeof(body),"%s tamamlandı. Bu çözümü kişisel bir emanet olarak bırakabilir veya topluluk kaydına taşıyabilirsin. İkisi de farklı bir iz bırakır.",d.object);
  snprintf(a,sizeof(a),"Kişisel çözüm / %d VK, +3 güven",reward(id,false));snprintf(b,sizeof(b),"Topluluk çözümü / %d VK, +2 itibar",reward(id,true));
  return {-1,head,body,a,b,"Henüz karar verme"};
 }
 snprintf(body,sizeof(body),"%s %s için teşekkür ederim. %s Güven %d/10.",d.past,d.object,st==4?"Emanetim bende kaldı.":"Çözümümüz topluluk kaydına geçti.",trust(id));
 if(Age84::enabled()){size_t n=strlen(body);snprintf(body+n,sizeof(body)-n," Hafıza: %s.",Age84::memoryLabel(id));}
 return {-1,head,body,"Kapat"};
}
bool secure(int id){
 if(!accessible(id)||s.stage[id]!=2||s.track!=id||dxz(hero,objectAt(id))>=1.6f)return false;
 auto &d=stories[id];
 if(d.kind==3){
  if(rpg.material[d.item]<d.qty){message("Onarım malzemesi eksik.",3);return false;}
  rpg.material[d.item]-=d.qty;int f=Polity23::townFaction(town(id));Polity23::s.supply[f]=std::min(100,Polity23::s.supply[f]+1);CombatFX::emit(hero+Y*.65f,{.3,1.8,2.4},22,1.3,.8,0);
 }
 if(d.kind==1)addTrust(peer(id),1);
 s.stage[id]=3;message("Kişisel görevin kanıtı alındı. Görevi veren kişiye dön.",4);Audio::event(3);checkpoint();return true;
}
bool deliver(int id){
 if(!beside(id)||s.stage[id]!=2||stories[id].kind!=2)return false;
 auto &d=stories[id];int t=town(id);int &n=Society::s.town[t].stock[d.item];
 if(rpg.material[d.item]<d.qty||n+d.qty>30){message("Malzeme eksik veya yerel depo dolu.",4);return false;}
 rpg.material[d.item]-=d.qty;n+=d.qty;s.stage[id]=3;s.track=id;checkpoint();Audio::event(3);message("Malzeme yerel depoya teslim edildi.",3);return true;
}
bool resolve(int id,bool communal){
 if(!beside(id)||s.stage[id]!=3)return false;
 int t=town(id),f=Polity23::townFaction(t),cash=reward(id,communal);
 Relic::s.town[t].treasury-=cash;g.vk+=cash;g.gxp+=4;
 addTrust(id,communal?1:3);Society::reputation(t,communal?2:1);if(communal)Polity23::change(f,2);
 World76::resolved(id,communal);Age84::remember(id,communal?2:4);s.stage[id]=communal?5:4;if(s.track==id)s.track=-1;
 checkpoint();Audio::event(3);message(communal?"Topluluk kaydına işlendi. İtibar arttı.":"Kişisel emanet korundu. Güven arttı.",4);return true;
}
bool choose(int n){
 if(!owned(page))return false;
 int pg=page;openPage(0);
 if(pg==journalPage){
  if(!validID(bookID)||n==3)return true;
  if(n==0||n==1){bookID=nextKnown(bookID,n==0?1:-1);openPage(journalPage);}
  else if(n==2){if(s.track==bookID)s.track=-1;else if(s.stage[bookID]==2||s.stage[bookID]==3)s.track=bookID;checkpoint();message(s.track<0?"Kişisel takip kapatıldı.":"Kişisel hedef işaretlendi.",3);}
  return true;
 }
 int id=selected;if(!validID(id))return true;
 if(pg==fieldPage){if(n==0&&secure(id))return true;return true;}
 if(!beside(id))return true;
 int st=s.stage[id];
 if(st==1&&n==0){s.stage[id]=2;s.track=id;checkpoint();message("Kişisel görev kabul edildi / F6 günlük.",4);}
 else if(st==2){if(n==0&&stories[id].kind==2){if(deliver(id))openPage(profile);}else if((n==0&&stories[id].kind!=2)||(n==1&&stories[id].kind==2)){s.track=id;checkpoint();message("Kişisel hedef işaretlendi.",3);}}
 else if(st==3&&n<2)resolve(id,n==1);
 return true;
}
}
