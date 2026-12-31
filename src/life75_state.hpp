namespace Life75 {
constexpr int count=108, profile=191, fieldPage=192, journalPage=195, object=980;
struct State {
 int magic=750108,track=-1;
 unsigned char stage[count]={}; // 0 unknown, 1 met, 2 accepted, 3 objective done, 4 private, 5 public
 unsigned char cityTrust[6]={};
 bool valid()const{
  if(magic!=750108||track< -1||track>=count)return false;
  for(auto v:stage)if(v>5)return false;
  for(auto v:cityTrust)if(v>10)return false;
  return track<0||(stage[track]==2||stage[track]==3);
 }
} s;
bool preview=false;
int selected=-1,bookID=-1;
bool owned(int p){return p==profile||p==fieldPage||p==journalPage;}
void open(int id);void openJournal();int near();void interact();const char* prompt();const char* bio(int);const char* name(int);const char* title(int);bool marker(V&);const char* targetLabel();bool choose(int);int trust(int);Speech line();
}
