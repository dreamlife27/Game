// Persistent inputs are the existing calibration, equipment and faction ledgers.
namespace Implant30 {
int kind();
int graft(){return Age84::enabled()&&kind()>=0?std::max(0,Age84::s.implant-1):0;}
const char* reaction(int trust){
 if(!graft())return "";
 return trust>=3?"Kolundaki devreleri tanıdım. Burada güvendesin. ":"O metal kolu görebileceğim yerde tut. ";
}
}

namespace Convoy89 {
bool allied(int a,int b){return a!=b&&Polity23::s.diplomacy[a][b]>=40;}
int escort(int a,int b){return Age84::enabled()&&allied(a,b)?1:0;}
int raid(int from,int to,int amount){
 auto &ledger=Age84::s;
 int a=Polity23::townFaction(from),b=Polity23::townFaction(to);
 int rival=ledger.rival[to];
 if(!Age84::enabled()||amount<=0||ledger.tension[to]<75||allied(a,b)||
    rival==b||Polity23::s.diplomacy[b][rival]>-45)return 0;
 Polity23::bond(b,rival,-2);
 ledger.tension[to]=std::min(100,int(ledger.tension[to])+3);
 Polity23::s.supply[b]=std::max(0,Polity23::s.supply[b]-1);
 message("Kervan baskını / Bir yük kaybedildi.",2);
 return 1;
}
void arrived(int from,int to,int qty,bool manual){
 if(!Age84::enabled()||qty<=0)return;
 int a=Polity23::townFaction(from),b=Polity23::townFaction(to);
 if(manual&&a!=b)Polity23::bond(a,b,2);
 int relief=qty*(manual?2:1)+escort(a,b)*qty;
 auto &t=Age84::s.tension[to];t=std::max(0,int(t)-relief);
 if(a!=b)Polity23::s.supply[b]=std::min(100,Polity23::s.supply[b]+qty);
}
}
