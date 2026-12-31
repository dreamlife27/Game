// V74: persistent regional road, separate from the story state.
namespace Border74 {
struct State {
 int magic=740031,phase=0,from=0,to=0,kind=0,permit=0,raid=0,settled=0,field=0;
 V at={0,.323f,10};float view=0,clock=0;
 bool valid()const {
  return magic==740031&&phase>=0&&phase<=2&&from>=0&&from<=19&&to>=0&&to<=19&&kind>=0&&kind<=3&&permit>=0&&permit<=2&&raid>=0&&raid<=2&&settled>=0&&settled<=1&&field>=0&&field<=1&&std::isfinite(clock)&&clock>=0&&clock<1e6&&std::isfinite(view)&&std::isfinite(at.x)&&std::isfinite(at.y)&&std::isfinite(at.z)&&fabsf(at.x)<=200&&fabsf(at.z)<=200&&(phase!=2||(fabsf(at.x)<=7&&at.z>=-32&&at.z<=13));
 }
} s;
bool testMode=false,preview=false;
bool active(){return s.phase!=0;}
bool enabled();
bool regional(int z){return z>=4&&z<=15&&z!=7;}
bool request(int dest,int kind=0);
bool early(int dest);
bool forest(bool field);
void remember();void restore();void tick(float);void interact();bool choose(int);bool legal(V);V target();const char* prompt();const char* name(int);const char* reason();int risk();int faction(int);int fee();Speech line();
constexpr int pg=190,object=974;
}
