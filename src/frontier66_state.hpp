// Additive V66 record, CRC-covered. No older serialized field is resized.
// Stages 0 offer, 1/2 evidence, 3 choice, 4 follow-up, 5 closed.
namespace Frontier66 {
struct State {
 int magic=660265,stage=0,choice=0,verified=0;
 float cityClock=0;
 bool valid()const{return magic==660265&&stage>=0&&stage<=5&&choice>=0&&choice<=2&&verified>=0&&verified<=1&&(stage>=4)==(choice>0)&&(stage!=5||verified==1)&&std::isfinite(cityClock)&&cityClock>=0&&cityClock<=3.e9f;}
} s;
constexpr int first=960,pg=180;
const V records[4]={{-1.65f,.323f,11.8f},{1.98f,.323f,-8.82f},{-1.12f,.323f,3.62f},{3.68f,.323f,8.93f}};
int near();bool owns(int);bool pageOwned(int);const char* prompt(int);void interact(int);Speech line();bool choose(int);
bool available();V target();const char* objective();
}
