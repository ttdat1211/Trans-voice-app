// S3 "Ung thư máu có lây không?": 30 s dọc, 30 fps. Bàn giấy nhìn từ trên: lá thư hỏi,
// bữa cơm chung, giường chung, túi máu, rồi khay tế bào giải thích vì sao. ../chung/giay.hpp.
// Chạy: STAMP=stamp.raw ./shot WIDTH HEIGHT FIRST COUNT  -> khung RGB24 ra stdout
#include "giay.hpp"
using namespace giay;

namespace shot{
// ---- Mốc thời gian (giây). sound.py và timeline.json dùng cùng mốc. ----
constexpr float FPS=30;
constexpr float FIRST=4.2f,EACH=4.2f,MOVE=.75f,HIT=1.9f; // trạm i từ FIRST+i*EACH; dấu ở +HIT
constexpr float WHY=16.8f,MEET=18.6f,CLOSE=20.2f,GONE=21.9f;
constexpr float OUT_A=23.3f,OUT_B=24.6f,CARD_A=26.6f,CARD_B=27.1f;
float hitAt(int i){return FIRST+i*EACH+HIT;}

enum{TABLE=20,COASTER};
constexpr float CR=.98f;                       // bán kính lót ly giấy
const Ink water(0x4E8FB0),pale(0xCFE3E6),kraft(0xC9A376),leaf(0x7FA365),wood(0xA8703F),blood(0xA92F2B),glass(0xE3EEEC);
const V LETTER(0,10.6f,0);
V spot(int i){const V p[4]={{-2.75f,3.6f,0},{2.75f,3.6f,0},{2.75f,-3.9f,0},{-2.75f,-3.9f,0}};return p[i];}
V coaster(int i){return spot(i)+V(i==1?.0f:i==0?.0f:0,-2.0f,.05f);}
vector<unsigned char> mask;
float stampInk(float u,float v){
  if(u<0||v<0||u>=1||v>=1)return 0;
  float x=u*799,y=v*799;int i=min(798,int(x)),j=min(798,int(y));x-=i;y-=j;
  auto g=[&](int a,int b){return mask[b*800+a]/255.f;};
  return mix(mix(g(i,j),g(i+1,j),x),mix(g(i,j+1),g(i+1,j+1),x),y);
}
Basis up(V p){return{p,X,Z,-Y};}               // y của vật đứng lên khỏi mặt bàn
void disc(Press&s,Basis b,float r,float depth,Ink face,int n=36){s.ring(b.p,b.x,b.y,0,r,0,tau,depth,face,n);}
void heart(Press&s,Basis b,float g,float d,Ink k){
  s.patch(40,1,k,[&](float u,float v){float a=u*tau;V q(16*cube(sinf(a)),13*cosf(a)-5*cosf(2*a)-2*cosf(3*a)-cosf(4*a),0);return b.at(q*(g/16*v)+Z*d);});
  s.patch(40,1,k*.8f,[&](float u,float v){float a=u*tau;V q(16*cube(sinf(a)),13*cosf(a)-5*cosf(2*a)-2*cosf(3*a)-cosf(4*a),0);return b.at(q*(g/16)+Z*(d*v));});
}

// ---------- lá thư hỏi ----------
void letter(Press&s,Basis b,float t){
  float out=ease(-.5f,1.1f,t),flap=.12f*sinf(t*2.1f);
  s.box(b,V(0,-1.35f,.05f),V(3.7f,2.5f,.05f),rose*.8f);
  s.quad(b.at(-1.85f,-.1f,.08f),b.at(1.85f,-.1f,.08f),b.at(.12f,1.25f,.1f+.2f*abs(flap)),b.at(-.12f,1.25f,.1f+.2f*abs(flap)),rose*.93f);
  Basis p=b.shift(V(0,-1.25f+1.25f*out,.16f)).roll(-.035f+.012f*sinf(t*1.6f));
  s.patch(10,8,core,[&](float u,float v){return p.at((u-.5f)*3.1f,(v-.5f)*2.75f,.03f+.1f*sq(2*u-1)*v+.05f*v*v);});
  for(int k=0;k<5;k++){                        // dòng chữ viết tay
    float y=.95f-.38f*k,w=(k==4?1.1f:2.3f)*ease(-.4f+.24f*k,.2f+.24f*k,t);if(w<.05f)continue;
    s.sweep(40,4,navy,[&](float u){float x=-1.2f+w*u;return p.at(x,y+.055f*sinf(x*19+k*3)*(.5f+.5f*sinf(x*4.3f+k)),.1f+.1f*sq(x/1.55f)*(.5f+y/2.75f));},[](float){return V(.018f);});}
  // thân phong bì: ba mảnh gập
  float z=.36f;
  s.quad(b.at(-1.85f,-.1f,z),b.at(-1.85f,-2.6f,z),b.at(.1f,-1.45f,z+.05f),b.at(.1f,-1.35f,z+.05f),rose);
  s.quad(b.at(1.85f,-2.6f,z),b.at(1.85f,-.1f,z),b.at(-.1f,-1.35f,z+.05f),b.at(-.1f,-1.45f,z+.05f),rose);
  s.quad(b.at(-1.85f,-2.6f,z+.03f),b.at(1.85f,-2.6f,z+.03f),b.at(.14f,-1.2f,z+.11f),b.at(-.14f,-1.2f,z+.11f),rose*1.12f);
  heart(s,b.shift(V(0,-1.45f,z+.1f)).roll(.05f*sinf(t*3)),.27f*(1+.06f*sinf(t*5)),.06f,red);
  // dấu hỏi giấy bật lên
  float g=ease(.25f,.75f,t)*(1+.18f*sinf(t*13)*expf(-3*max(0.f,t-.6f)));
  if(g>.02f){Basis q=b.shift(V(1.18f,.3f,.55f)).roll(-.16f+.13f*sinf(t*2.7f));
    s.sweep(26,6,yellow,[&](float u){float a=mix(2.9f,-1.45f,sat(u/.78f));V o=xy(a)*.33f+V(0,.35f,0);if(u>.78f)o=mix(xy(-1.45f)*.33f+V(0,.35f,0),V(0,-.22f,0),(u-.78f)/.22f);return q.at(o*g);},[&](float){return V(.09f*g);});
    s.ball(q.at(0,-.47f*g,0),V(.115f*g),yellow,14,10);}
}
// ---------- bữa cơm chung ----------
void bowl(Press&s,Basis b,float r,Ink k){
  s.lathe(b,k,{{0,r*.45f},{.06f,r*.5f},{.16f,r*.62f},{.34f,r*.88f},{.52f,r},{.54f,r*.96f},{.36f,r*.8f}},30);
  s.tor(b.at(0,.53f),b.x,b.z,r*.985f,.03f,core,36,6);
}
void sticks(Press&s,V tip,V tail,float open){
  V d=unit(tail-tip),n=unit(cross(d,Z));
  for(int j:{-1,1})s.tube(tip+n*(j*open),tip+n*(j*(.07f+open*.5f))+d*2.1f,.022f,.05f,wood,8);
}
void meal(Press&s,V c,float t){
  s.patch(48,1,Ink(0xE9DCC3),[&](float u,float v){V d=xy(u*tau);return c+V(d.x*2.05f*v,d.y*1.68f*v,.03f);});
  s.patch(48,1,teal,[&](float u,float v){V d=xy(u*tau);return c+V(d.x*(1.86f+.07f*v),d.y*(1.5f+.07f*v),.04f);});
  Basis D=up(c+V(0,.62f,.04f));                // đĩa chung: rau, trứng, cà chua
  s.lathe(D,glass,{{0,.6f},{.07f,.66f},{.17f,.92f},{.19f,.93f},{.14f,.84f},{.12f,0}},36);s.tor(D.at(0,.185f),X,Y,.9f,.028f,water,40,6);
  for(int k=0;k<16;k++){float a=k*2.399f,r=.6f*sqrtf((k+.5f)/16);Basis e=up(c+V(r*cosf(a),.62f+r*sinf(a),.23f+.1f*(1-r))).yaw(a*3).pitch(.4f*signedf(k));
    if(k%4==1)s.oval(e.p,e.x*.15f,e.y*.1f,e.z*.15f,red*1.1f,12,8);else if(k%4==3)s.cushion(e,V(.27f,.12f,.2f),.05f,yellow,2);
    else s.patch(6,2,leaf*(1+.2f*signedf(k+5)),[&](float u,float v){return e.at((u-.5f)*.5f,.05f+.07f*sinf(u*7+k),(v-.5f)*.3f*sinf(pi*(.08f+.84f*u)));});}
  V bA=c+V(-.98f,-.62f,.04f),bB=c+V(.98f,-.62f,.04f);
  for(int j=0;j<2;j++){V p=j?bB:bA;bowl(s,up(p),.62f,j?water:Ink(0xD98C7C));
    for(int k=0;k<46;k++){float a=k*2.399f,r=.5f*sqrtf((k+.5f)/46);Basis e=up(p+V(r*cosf(a),r*sinf(a),.44f+.17f*(1-sq(r/.52f)))).yaw(randf(k)*6).pitch(.5f*signedf(k+9));s.oval(e.p,e.x*.085f,e.y*.045f,e.z*.05f,core,7,5);}}
  // hai đôi đũa thay nhau gắp từ đĩa chung về bát
  for(int j=0;j<2;j++){float side=j?1:-1,ph=fract(t*.42f+.5f*j);
    V dish=c+V(side*.22f,.6f,.34f),own=(j?bB:bA)+V(0,.05f,.68f),tip=mix(dish,own,window(.2f,.45f,.7f,.95f,ph));tip.z+=.55f*sinf(pi*step(.2f,.45f,ph))+.45f*sinf(pi*step(.7f,.95f,ph));
    bool hold=ph>.14f&&ph<.54f;sticks(s,tip,tip+V(side*1.45f,-1.05f,1.15f),hold?.035f:.085f);
    if(hold)s.cushion(up(tip-V(0,0,.03f)).yaw(j+.5f),V(.24f,.11f,.18f),.05f,j?leaf:yellow,2);}
  for(int j:{-1,1})for(int k=0;k<2;k++){       // hơi nóng: dải giấy mảnh
    float u=fract(t*.4f+k*.5f+j*.2f);V p=(j<0?bA:bB)+V(.16f*(k*2-1),.05f,.75f+.9f*u);float g=sinf(pi*u);
    s.patch(12,1,core,[&](float a,float v){return p+V(.09f*sinf(a*6+t*2.5f+k*2)+(v-.5f)*.045f*g,(a-.3f)*.52f*g,.3f*a);});}
}
// ---------- giường chung ----------
void bed(Press&s,V c,float t){
  s.cushion(up(c+V(0,-.05f,.12f)),V(3.7f,.3f,3.25f),.1f,core,3);
  s.box(c+V(0,1.68f,.3f),V(3.95f,.16f,.6f),wood);
  float br=.05f*sinf(t*2.2f);
  for(int j:{-1,1}){Basis p=up(c+V(j*.86f,1.02f+.02f*sinf(t*2.2f+j),.42f)).yaw(j*.07f+.03f*sinf(t*1.4f+j));
    s.cushion(p,V(1.52f,.36f,.92f),.17f,j<0?rose:teal,4);
    s.oval(p.at(0,.17f),p.x*.34f,p.y*.05f,p.z*.2f,j<0?rose*.86f:teal*.86f,16,8);}
  heart(s,Basis{c+V(0,.98f,.62f+.06f*sinf(t*4.4f))}.roll(.12f*sinf(t*2.6f)),.27f*(1+.08f*sinf(t*4.4f)),.1f,red);
  auto quilt=[&](float u,float v){             // chăn phủ hai chỗ nằm
    float x=(u-.5f)*4.0f,y=mix(.42f,-1.72f,v),l=x+.86f,r=x-.86f;
    float h=.36f+(.24f+br)*expf(-l*l*3.2f)+(.24f-br)*expf(-r*r*3.2f)+.035f*sinf(x*5+y*3+t*.8f);
    h*=mix(1.f,.92f,ease(.7f,1.f,v));h-=.3f*ease(1.78f,2.f,abs(x));return c+V(x,y+.03f*sinf(x*4),h);};
  for(int a=0;a<8;a++)for(int d=0;d<5;d++){    // chần ô vuông
    Ink k=(a+d)%2?navy:(a*3+d)%4==0?yellow:Ink(0xE8D7BF);
    s.patch(5,5,k,[&](float u,float v){float U=(a+u)/8,W=(d+v)/5;return quilt(U,W)+Z*(.05f*sqrtf(max(0.f,sinf(pi*u)*sinf(pi*v))));});}
  s.sweep(30,6,core,[&](float u){return quilt(.01f+.98f*u,.0f)+V(0,.02f,.06f);},[](float){return V(.085f);});
}
// ---------- túi máu được sàng lọc ----------
void bag(Press&s,V c,float t,float ok){
  s.cushion(up(c+V(0,-.02f,.08f)),V(3.5f,.12f,3.15f),.05f,glass,2);           // khay
  Basis b=Basis{c+V(-.45f,.1f,.32f)}.roll(.06f+.015f*sinf(t*2));
  s.cushion(b,V(1.75f,2.3f,.42f),.17f,pale,4);
  float lev=.78f+.05f*sinf(t*2.4f);
  s.patch(20,12,blood,[&](float u,float v){float x=(u*2-1),y=mix(-1.03f,lev+.05f*sinf(u*8+t*4),v);return b.at(x*.76f,y,.215f+.09f*sqrtf(max(0.f,(1-x*x)*(1-sq(y/1.12f)))));});
  s.box(b,V(0,1.22f,0),V(.9f,.2f,.14f),core);for(int j:{-1,1})s.tube(b.at(j*.22f,1.28f),b.at(j*.22f,1.55f),.07f,.07f,j<0?red:core,10);
  s.box(b,V(0,-.12f,.34f),V(1.05f,.98f,.035f),core);                             // nhãn
  for(int k=0;k<3;k++)s.box(b,V(-.12f-.05f*k,.2f-.13f*k,.365f),V(.62f-.1f*k,.045f,.015f),navy);
  Basis ck=b.shift(V(.08f,-.35f,.38f));if(ok>.02f){                            // dấu tích xanh
    V a(-.2f,.02f,0),m(-.05f,-.14f,0),e(.27f,.22f,0);float g=min(1.f,ok*2),h=sat(ok*2-1);
    s.beam(ck.at(a),ck.at(mix(a,m,g)),.085f,.04f,leaf*.85f);if(h>0)s.beam(ck.at(m-V(.03f,-.0f,0)),ck.at(mix(m,e,h)),.085f,.04f,leaf*.85f);}
  auto tube=[&](float u){return bez(b.at(-.22f,1.5f),c+V(.1f,2.2f,.25f),c+V(2.1f,1.9f,.2f),c+V(1.28f,-1.15f,.25f),u);};
  s.sweep(40,8,red,tube,[](float){return V(.05f);});
  for(int k=0;k<5;k++){float u=fract(t*.22f+k/5.f);V p=tube(u);s.ball(p,V(.095f*ease(0,.08f,u)*ease(1,.92f,u)),red*1.15f,10,8);}
  // kính lúp soi qua túi: bước sàng lọc
  float a=t*1.5f;V m=c+V(-.3f+.62f*sinf(a),.32f+.62f*sinf(a*.63f+1),1.05f);m=mix(m,c+V(.98f+.05f*sinf(a),-.55f+.04f*sinf(a*1.3f),.95f),ease(.0f,.6f,ok));Basis L{m};L=L.roll(-.7f+.1f*sinf(a));
  s.tor(m,L.x,L.y,.52f,.075f,navy,40,8);s.tube(L.at(0,-.56f),L.at(0,-.74f),.06f,.06f,core,10);s.tube(L.at(0,-.72f),L.at(0,-1.5f),.1f,.12f,yellow,12);
}
// ---------- khay tế bào: vì sao không lây ----------
void dish(Press&s,V c,float t,float q){
  s.lathe(up(c),glass,{{0,2.12f},{.1f,2.16f},{.34f,2.16f},{.36f,2.06f},{.12f,2.0f},{.1f,0}},60);
  s.tor(c+Z*.36f,X,Y,2.11f,.05f,teal,60,8);
  s.patch(56,1,Ink(0xE9B7A4),[&](float u,float v){V d=xy(u*tau);return c+V(d.x*2.0f*v,d.y*2.0f*v,.125f);});
  float in=ease(WHY+.45f,MEET,q),near=ease(MEET+.15f,CLOSE,q),gone=ease(CLOSE+.5f,GONE,q);
  V bp=c+mix(V(-3.3f,2.7f,1.3f),V(0,.05f,.7f),in)+V(.05f*sinf(q*3),.05f*sinf(q*2.3f),0);
  auto clear=[&](V p){V d=p-bp;d.z=0;float l=len(d);float want=.98f*in*(1-gone);return l<want?p+unit(d+V(.001f,0,0))*(want-l):p;};
  for(int k=0;k<9;k++){float a=k*2.399f+.22f*sinf(q*.6f+k),r=k<3?.75f:1.5f;V p=clear(c+V(r*cosf(a),r*sinf(a),.36f));
    V d=p-c;d.z=0;float l=len(d);if(l>1.62f)p=c+d*(1.62f/l)+Z*.36f;
    redCell(s,up(p).yaw(q*.3f+k).pitch(.35f*sinf(q*1.1f+k)),.33f,k+4);}
  for(int k=0;k<5;k++){                        // bạch cầu tiến lại, vây quanh, rồi tản ra
    float a=tau*k/5+.4f;V far=c+V(1.45f*cosf(a+.3f),1.45f*sinf(a+.3f),.52f),ring=bp+V(.93f*cosf(a+.25f*sinf(q)),.93f*sinf(a+.25f*sinf(q)),.12f);
    ring=mix(ring,c+V(.62f*cosf(a),.62f*sinf(a),.6f),gone);
    V p=mix(far,ring,near*(1-ease(GONE,GONE+.9f,q)));p.z+=.07f*sinf(q*5+k*1.3f);
    float sc=1+.1f*sinf(pi*step(CLOSE-.2f,CLOSE+.5f,q));whiteCell(s,up(p).yaw(q*.5f+k),.42f*sc,k+11);}
  if(gone<.98f&&q>WHY-.5f){float g=1-gone;blastCell(s,Basis{bp}.pitch(.5f).roll(.09f*sinf(q*4)*(1-near)+gone*2.4f),V(.62f,.6f,.56f)*max(.04f,g),5,gone>.1f?0:near>.8f?.55f:1,V(sinf(q*2.6f),-.1f,0));}
  if(gone>.15f)for(int k=0;k<12;k++){          // tan thành vụn giấy
    float u=step(CLOSE+.7f+.03f*k,GONE+.75f+.05f*k,q);if(u<=0||u>=1)continue;float a=k*2.399f;V p=c+V(cosf(a)*(.2f+1.2f*u),sinf(a)*(.2f+1.2f*u),.8f+1.3f*u*(1-u));
    Basis e=Basis{p}.roll(a+u*5).pitch(u*7);s.box(e,O,V(.17f,.13f,.015f)*(1-u),purple);}
}
void stampTool(Press&s,V hit,float off){
  Basis b=up(hit+V(1.7f*off,-1.1f*off,3.4f*off)).roll(-.5f*off).pitch(.35f*off);
  s.lathe(b,kraft,{{0,0},{0,CR*.93f},{.06f,CR*.95f},{.3f,CR*.93f},{.34f,CR*.86f},{.36f,.3f}},44);
  s.lathe(b.shift(V(0,.34f,0)),teal*.8f,{{0,.34f},{.08f,.32f},{.18f,.17f},{.55f,.15f},{.68f,.24f},{.85f,.31f},{1.02f,.28f},{1.13f,.14f},{1.16f,0}},26);
  s.tor(b.at(0,.5f),b.x,b.z,.2f,.05f,yellow,26,8);
}

void take(int f,int w,int h){
  float t=f/FPS,q=(f/2*2)/FPS;                 // vật thể theo nấc 15 hình/giây
  Lens l(w,h);
  V aim=LETTER+V(0,.75f,0);float span=4.9f-.25f*ease(0,FIRST,t);
  for(int i=0;i<4;i++){float a=FIRST+i*EACH-MOVE*.5f,u=ease(a,a+MOVE,t);
    aim=mix(aim,spot(i)+(i==3?V(0,.1f,0):V(0,-.33f,0)),u);span=mix(span,(i==3?5.15f:5.2f)-.2f*step(a+MOVE,a+EACH,t),u);
    span+=.9f*sinf(pi*step(a,a+MOVE,t));}
  float o=ease(OUT_A,OUT_B,t);aim=mix(aim,V(0,1.5f,0),o);span=mix(span,12.9f-.3f*step(OUT_B,CARD_A,t),o);
  float kick=0;for(int i=0;i<3;i++){float u=t-hitAt(i);if(u>=0)kick+=expf(-9*u)*sinf(u*60);}
  aim+=V(.012f,.03f,0)*kick;
  V eye=aim+V(-.7f+.3f*sinf(t*.6f),-6.2f,12.5f);
  l.view(eye,aim,span);

  Press s;
  if(t<FIRST+1||t>OUT_A)letter(s,Basis{LETTER}.roll(.04f),q);
  for(int i=0;i<3;i++){
    float u=q-hitAt(i),jump=u>0&&u<.7f?.13f*abs(sinf(pi*u/.35f))*expf(-4*u):0;
    if(q>OUT_B){float v=q-OUT_B-.14f*i;if(v>0)jump+=.12f*abs(sinf(pi*v/.42f))*expf(-1.6f*v);}
    V c=spot(i)+V(0,.85f,jump);
    if(i==0)meal(s,c,q);else if(i==1)bed(s,c,q);else bag(s,c,q,ease(-1.05f,-.35f,u));
    V p=coaster(i);disc(s,Basis{p},CR+.07f,.04f,core,56);disc(s,Basis{p+Z*.03f},CR,.03f,Ink(0xFFFAEE,COASTER),56);
    float a=ease(-.62f,-.03f,u);if(u>-.62f&&u<.8f)stampTool(s,p+Z*.04f,u<0?1-a*a:ease(.13f,.75f,u));
  }
  dish(s,spot(3)+V(0,-.1f,.02f),t,q);
  // vật nhỏ rải trên bàn: ly trà, hoa giấy, lá
  {Basis g=up(V(0,-.35f,0));s.lathe(g,yellow,{{0,.3f},{.05f,.33f},{.5f,.42f},{.52f,.39f},{.4f,.36f},{.4f,0}},24);disc(s,Basis{V(0,-.35f,.43f)},.36f,.01f,wood,24);}
  for(int k=0;k<9;k++){const V P[9]={{-5.0f,7.4f,0},{4.9f,7.9f,0},{0,6.9f,0},{-5.3f,-.2f,0},{5.4f,-.3f,0},{.1f,-7.6f,0},{-4.2f,12.4f,0},{4.3f,11.2f,0},{4.9f,-8.2f,0}};
    Basis e=Basis{P[k]+Z*.06f}.roll(k*1.7f+.05f*sinf(q*1.5f+k));Ink c=k%3==0?rose:k%3==1?yellow:core;
    for(int j=0;j<6;j++){Basis r=e.roll(j*tau/6);s.patch(6,3,c,[&](float u,float v){return r.at((v-.5f)*.3f*sinf(pi*(.1f+.85f*u)),.06f+.4f*u,.05f+.16f*u*u);});}
    s.ball(e.at(0,0,.1f),V(.1f),k%3==1?red:yellow,10,8);
    for(int j:{-1,1}){Basis r=e.roll(2.2f+j*.5f);s.patch(6,2,leaf,[&](float u,float v){return r.at((v-.5f)*.28f*sinf(pi*(.05f+.92f*u)),.35f+.55f*u,.02f+.06f*abs(v-.5f));});}}
  Shade cast(s,V(-.55f,.5f,1),V(aim.x,aim.y,0),max(14.f,span*2.7f),min(2400,int(w*2.2f)));
  s.quad(V(-20,-22,0),V(20,-22,0),V(20,30,0),V(-20,30,0),Ink(0xEBDCC2,TABLE));

  if(t>CARD_A){
    V z=unit(aim-eye),x=unit(cross(z,Y)),y=cross(x,z);float u=ease(CARD_A,CARD_B,t),hh=span*.5f*h/w*(7/len(aim-eye));V o=eye+z*7-y*(hh*2.3f*(1-u));
    s.block(o,x*hh,y*(hh*1.12f),z*.02f,Ink(0xFBF1DE,CARD));s.block(o+y*(hh*1.12f),x*hh,y*.02f,z*.025f,Ink(0x79AAA3,CARD));
    float g=hh/5.4f;auto on=[&](float a,float b){return Basis{o+x*(a*hh)-y*(b*hh)-z*.4f,x,y,-z}.roll(.06f*sinf(q*2+a*5));};
    for(int j:{-1,1})s.cushion(on(j*.115f,.68f).roll(j*-.1f),V(.98f,1.25f,.3f)*g,.12f*g,j<0?rose:teal,4);
    heart(s,on(0,.66f).shift(Z*(.25f*g)),.34f*g*(1+.07f*sinf(q*4.4f)),.1f*g,red);
  }
  l.sun=cast.sun;l.sun.resolution=1;
  auto shader=[&](Sample a){
    if(a.m==CARD)return a.base*(.985f+.018f*grain(a.p));
    V base=a.base;float sh=cast.at(a.p,a.n);
    if(a.m==TABLE){                            // khăn bàn kẻ ô
      auto band=[](float v){float u=fract(v/1.5f);return ease(0,.02f,u)*ease(.5f,.48f,u);};
      float x=a.p.x*.966f+a.p.y*.259f,y=-a.p.x*.259f+a.p.y*.966f;
      base=mix(base,rgb(0xD5C6A6),.5f*band(x)+.5f*band(y));
      float e=min(abs(fract(x/1.5f)-.75f),abs(fract(y/1.5f)-.75f));base=mix(base,rgb(0xC98A78),.55f*ease(.016f,.008f,e));
    }
    if(a.m==COASTER){
      int i=0;float best=1e9;for(int k=0;k<3;k++){float d=len2(a.p-coaster(k));if(d<best){best=d;i=k;}}
      V d=a.p-coaster(i);float c=cosf(.12f),sn=sinf(.12f),x=(c*d.x+sn*d.y)/(CR*1.84f)+.5f,y=.5f-(-sn*d.x+c*d.y)/(CR*1.84f),r=sqrtf(d.x*d.x+d.y*d.y);
      if(q>=hitAt(i)){float wear=ease(-.72f,-.3f,noise(d.x*19+i*9,d.y*19)+.45f*noise(d.x*60,d.y*60+i*5));base=mix(base,rgb(0x23705F),stampInk(x,y)*mix(.4f,.97f,wear));}
      else if(abs(r-CR*.84f)<.014f&&fract(atan2f(d.y,d.x)*5.4f)<.58f)base=base*.62f;
    }
    // nắng qua khung cửa sổ
    float wx=a.p.x*.93f+a.p.y*.36f+a.p.z*.4f+1.4f,wy=-a.p.x*.36f+a.p.y*.93f-a.p.z*.3f;
    auto pane=[](float v,float n,float b){float u=abs(fract(v/n)-.5f)*n;return ease(b,b+.35f,n*.5f-u);};
    float win=pane(wx,4.6f,.16f)*pane(wy,5.6f,.16f);
    return paper(a,base,sh*mix(.66f,1.f,win),V(1.06f,.92f,.75f),V(.42f,.44f,.47f));
  };
  l.shoot(s,shader,[](V){return rgb(0xE9D9BE);},.4f);
  if(t<CARD_A)l.lensblur(l.cam.focus,14,1.1f,8);
  l.f.halo(.1f,.86f,.014f);
  l.print(.4f*(1-ease(CARD_A,CARD_B,t)),.008f,.86f,1.02f);
}
}

int main(int argc,char**argv){
  if(argc!=5)return 2;
  shot::mask.resize(640000);
  FILE*f=fopen(getenv("STAMP")?getenv("STAMP"):"stamp.raw","rb");if(!f||fread(shot::mask.data(),1,640000,f)!=640000)return 3;fclose(f);
  int w=atoi(argv[1]),h=atoi(argv[2]),a=atoi(argv[3]),n=atoi(argv[4]);
  for(int i=a;i<a+n;i++)shot::take(i,w,h);
}
