// S2 "Tôi là một tế bào blast": 45 s dọc, 30 fps. Nhà máy tủy xương bằng giấy cắt.
// Kỹ thuật giấy (mảnh múi chồng mép, lõi giấy trắng lộ ở mép cắt, chuyển động theo nấc)
// học từ phong cách #426 Dimensional paper animation, C++ 3D Styles (MIT, petergpt/cpp-3d-styles).
// Chạy: ./shot WIDTH HEIGHT FIRST COUNT  -> khung RGB24 ra stdout
#include "bench.hpp"

namespace shot{
// ---- Mốc thời gian (giây). sound.py và timeline.json dùng cùng mốc. ----
constexpr float FPS=30;
constexpr float BUD_A=.3f,BUD_B=2.2f;          // nụ giấy mở, blast ló ra
constexpr float PULL_A=3.6f,PULL_B=5.6f;       // lùi máy, thấy cổng
constexpr float KIT[3]={8,10.7f,13.4f};        // hồng cầu, bạch cầu, tiểu cầu nhảy lên
constexpr float FOCUS_A=15.2f,FOCUS_B=17.f;    // về lại blast
constexpr float SPLIT=16.5f,SPLIT_K=3.f;       // blast thứ n sinh lúc SPLIT+SPLIT_K*log2(n+1)
constexpr float WIDE_A=21.5f,WIDE_B=26.f;      // thấy cả nhà máy
constexpr float SLOW_A=24,SLOW_B=32;           // băng chuyền chậm rồi dừng
constexpr float WARM_A=32.5f,WARM_B=36;        // ánh sáng ấm
constexpr float CARD_A=39.9f,CARD_B=40.4f;     // tờ giấy trượt lên

enum{PAPER,EDGE,DARK,CARD};
const Ink red(0xC8423B),white(0xF6F5F0),yellow(0xE9B949),purple(0x7455B4),trainee(0xF0A98C),
  core(0xFFF6E6,EDGE),cream(0xF4EDE0),teal(0x79AAA3),navy(0x2F5663),tan_(0xD99A4E),rose(0xD98C7C),dark(0x2B2230,DARK);

// ---------- bộ tế bào giấy dùng chung (A02) ----------
// shape(dir) trả điểm trên bề mặt trong hệ tọa độ của tế bào. Mỗi múi là một mảnh giấy riêng.
template<class F>void gores(Press&s,const Basis&b,int n,Ink ink,F shape,int seed,float twist=.3f,float lip=.035f){
  for(int k=0;k<n;k++){
    Ink c=ink*(1+.05f*signedf(seed*31+k));
    auto panel=[&](float u,float v){
      float ph=(.002f+.996f*v)*pi,a=(k+u*1.05f+twist*sinf(pi*v))*tau/n;
      V d={sinf(ph)*cosf(a),cosf(ph),sinf(ph)*sinf(a)};
      return b.at(shape(d)*(1+lip*(1-u)*sinf(ph)));
    };
    s.patch(3,12,c,panel);
    s.patch(1,12,core,[&](float u,float v){V q=panel(u*.075f,v);return q+unit(q-b.p)*.004f;});
  }
}
void redCell(Press&s,Basis b,float r,int seed){
  gores(s,b,11,red,[&](V d){
    float rho=min(1.f,sqrtf(d.x*d.x+d.z*d.z));
    float h=.62f*sqrtf(max(0.f,1-rho*rho))*(.3f+1.9f*rho*rho-1.05f*rho*rho*rho*rho);
    return V(d.x,copysignf(h,d.y),d.z)*r;},seed,.15f,.03f);
}
void whiteCell(Press&s,Basis b,float r,int seed){
  gores(s,b,12,white,[&](V d){return d*(r*(1+.07f*sinf(5*d.x+seed)*sinf(5*d.y+1)));},seed,.45f,.06f);
}
void platelet(Press&s,Basis b,float r,int seed){
  gores(s,b,8,yellow,[&](V d){float a=atan2f(d.z,d.x);return V(d.x,d.y*.42f,d.z)*(r*(1+.2f*cosf(8*a)));},seed,0,.05f);
}
// Blast: hệ b.z hướng về người xem. open 0..1 độ mở mắt, look: hướng nhìn.
void blastCell(Press&s,Basis b,V size,int seed,float open,V look){
  gores(s,b,13,purple,[&](V d){float k=1+.05f*sinf(4*d.x+seed)*cosf(4*d.y+seed*.7f);return V(d.x*size.x,d.y*size.y,d.z*size.z)*k;},seed,.4f,.05f);
  float r=size.x;
  for(int j:{-1,1}){
    Basis e=b.shift(V(j*.34f*r,.17f*size.y,.0f)).yaw(j*.3f);
    float h=max(.05f,open);
    V q=e.at(0,0,.92f*r);
    if(open<.24f){                           // mắt nhắm: một nét cong
      s.sweep(10,5,dark,[&](float t){float x=2*t-1;return e.at(x*.2f*r,(-.02f-.09f*(1-x*x))*r,(1.0f-.05f*x*x)*r);},[&](float){return V(.02f*r);},e.z);
      continue;}
    s.oval(q,e.x*(.215f*r),e.y*(.27f*r*h),e.z*(.09f*r),core,16,10);
    if(open>.2f)s.oval(q+e.x*(look.x*.07f*r)+e.y*(look.y*.1f*r*h)+e.z*(.062f*r),e.x*(.115f*r),e.y*(.15f*r*min(1.f,h*1.1f)),e.z*(.05f*r),dark,12,8);
    // mí mắt giấy
    s.patch(8,2,purple*.72f,[&](float u,float v){float a=pi*u;return q+e.x*(cosf(a)*.235f*r)+e.y*((sinf(a)*.27f*h+.03f*v+.015f)*r)+e.z*((.03f+.09f*v)*r);});
  }
  s.sweep(10,5,dark,[&](float t){float x=2*t-1;return b.at(x*.15f*r,(-.25f-.05f*x*x)*size.y,1.0f*size.z*(1-.02f*x*x));},[&](float){return V(.018f*r);},b.z);
}

// ---------- nhà máy tủy xương (A01) ----------
constexpr float BX=1.9f,LEN=2*BX,HOP=2.2f,GAP=2.65f,TOP=2.3f,SPACE=.76f,LEDGE=.66f;
constexpr float GATE=2.75f;                   // vị trí cổng trên tầng 1
constexpr float PATH=3*LEN+2*HOP;
float beltY(int i){return TOP-GAP*i;}
V pathAt(float s){
  int i=0;
  while(i<2&&s>LEN+HOP){s-=LEN+HOP;i++;}
  float side=i%2?-1:1;
  if(s<=LEN||i==2)return V(side*(s-BX),beltY(i),.35f);
  float t=(s-LEN)/HOP;
  return V(side*(BX+.5f*sinf(pi*t)),beltY(i)+.25f*sinf(pi*min(1.f,t*2))*(1-t)-GAP*t*t,.35f);
}
float travel(float t){                        // quãng băng chuyền đã chạy
  if(t<SLOW_A)return t;
  float d=SLOW_B-SLOW_A,u=sat((t-SLOW_A)/d);
  return SLOW_A+d*(u-u*u*u+.5f*u*u*u*u);      // vận tốc 1-3u²+2u³
}
struct Station{V p;int parent;float born;};
vector<Station> stations(){
  auto at=[](int b,float x){return V(x,beltY(b)+LEDGE,-.5f);};
  // Chỗ đứng trên bệ phía sau băng chuyền, tầng 1 trước rồi lan xuống.
  struct P{int b;float x;int parent;};
  static const P k[]={{0,-.35f,0},{0,-1.02f,0},{0,1.72f,0},{0,-1.69f,1},{1,1.7f,2},{1,1.03f,4},{1,.36f,5},{1,-.31f,6},
    {2,-1.7f,7},{1,-.98f,7},{2,-1.03f,8},{1,-1.65f,9},{2,-.36f,10},{2,.31f,12},{2,.98f,13},{2,1.65f,14}};
  vector<Station> v;int n=0;
  for(auto&a:k){v.push_back({at(a.b,a.x),a.parent,n?SPLIT+SPLIT_K*log2f(n+1.f):-1});n++;}
  return v;
}
void factory(Press&s,float run){
  for(int i=0;i<3;i++){
    float y=beltY(i),side=i%2?-1:1;
    s.box(V(0,y-.06f,.35f),V(LEN+.1f,.07f,.92f),navy);
    s.box(V(0,y-.3f,.35f),V(LEN-.2f,.34f,.7f),tan_);
    s.box(V(0,y-.115f,.815f),V(LEN+.12f,.03f,.02f),core);
    s.box(V(0,y-.475f,.7f),V(LEN-.16f,.03f,.05f),core);
    for(int j=0;j<8;j++){                     // bánh răng giấy quay theo băng
      Basis b=Basis{V(-1.65f+.471f*j,y-.29f,.74f)}.roll(-side*run/.13f);
      s.ring(b.p,b.x,b.y,0,.135f,0,tau,.05f,j%2?cream:rose,16);
      s.box(b,V(0,0,.035f),V(.22f,.035f,.02f),navy);
      s.box(b,V(0,0,.035f),V(.035f,.22f,.02f),navy);
    }
    int m=int(LEN/.38f);                       // nan băng chuyền
    for(int j=0;j<m;j++){float x=fract((j*.38f+run)/(m*.38f))*(m*.38f)-BX;
      s.box(V(side*x,y-.018f,.35f),V(.05f,.022f,.9f),core*.93f);}
    s.box(V(0,y+LEDGE-.42f,-.5f),V(LEN+.35f,.09f,.75f),cream*.95f); // bệ phía sau
    s.box(V(0,y+LEDGE-.75f,-.56f),V(LEN+.25f,.58f,.6f),rose*.9f);
    for(int j=0;j<15;j++)s.box(Basis{V(-1.89f+.27f*j,y+LEDGE-.62f,-.24f)}.roll(pi/4),O,V(.1f,.1f,.02f),j%2?cream:tan_);
  }
  for(int i=0;i<2;i++){                        // máng trượt
    float side=i%2?-1:1;
    auto rail=[&](float u,float o){V q=pathAt(i*(LEN+HOP)+LEN+u*HOP);return q+V(side*(o+.36f*sinf(pi*min(1.f,u*1.15f))),-.05f-.06f*u,0);};
    s.patch(14,2,cream,[&](float u,float v){V q=rail(u,.06f);q.z=-.05f+.8f*v;return q;});
    s.patch(14,1,core,[&](float u,float v){V q=rail(u,.06f+.05f*v);q.z=.76f;return q;});
  }
  // Phễu đầu vào và cổng "tốt nghiệp"
  float y=beltY(0);
  s.box(V(-2.15f,y+.42f,.35f),V(.5f,1.05f,1.05f),teal*.72f);
  s.box(V(-1.89f,y+.38f,.35f),V(.03f,.8f,.8f),dark);
  s.box(V(-2.15f,y+.97f,.35f),V(.6f,.06f,1.15f),core);
  float gx=GATE-BX;
  for(float z:{-.18f,.88f})s.box(V(gx,y+.42f,z),V(.42f,.95f,.09f),yellow);
  s.box(V(gx,y+.95f,.35f),V(.5f,.2f,1.24f),red);
  s.box(V(gx,y+1.06f,.35f),V(.56f,.03f,1.3f),core);
  for(int j=0;j<5;j++)s.box(Basis{V(gx-.16f+.08f*j,y+.95f,.985f)}.roll(pi/4),O,V(.045f,.045f,.02f),core);
  // Mũ tốt nghiệp trên nóc cổng
  Basis hat=Basis{V(gx,y+1.25f,.45f)}.pitch(.28f).yaw(.5f);
  s.box(hat,V(0,-.08f,0),V(.24f,.16f,.24f),navy);
  s.box(hat,V(0,.02f,0),V(.52f,.035f,.52f),navy);s.box(hat,V(0,.045f,0),V(.05f,.02f,.05f),yellow);
  s.rod(hat.at(0,.05f,0),hat.at(.24f,.045f,.24f),.012f,yellow,5);s.rod(hat.at(.24f,.045f,.24f),hat.at(.25f,-.16f,.26f),.02f,yellow,5);
}
void bone(Press&s){
  s.quad(V(-9,-12,-1.75f),V(9,-12,-1.75f),V(9,12,-1.75f),V(-9,12,-1.75f),teal);
  // Bè xương xốp: các vòng giấy lồng nhau
  for(int i=0;i<34;i++){
    float r=.38f+.42f*randf(i+3);V p={-3.6f+7.2f*randf(i+50),-6.f+12.f*(i+randf(i+90))/34,-1.6f+.16f*randf(i+7)};
    s.ring(p,X,Y*(.8f+.3f*randf(i+12)),r,r+.13f,0,tau,.05f,i%3?cream*.93f:teal*1.12f,30);
  }
  // Ba lớp vỏ xương ôm quanh khung
  for(int k=0;k<3;k++){
    float z=.95f-.62f*k,W=3.12f-.17f*k,H=5.3f-.22f*k;Ink c=k==0?cream:k==1?rose*1.12f:tan_*1.1f;
    auto in=[&](float u,float o){float a=u*tau;V d=xy(a);
      return V(signpow(d.x,.55f)*(W+o+.09f*sinf(5*a+k*2)),signpow(d.y,.55f)*(H+o+.1f*sinf(7*a+k))-.35f,z);};
    s.patch(120,1,c,[&](float u,float v){return in(u,v*6);});
    s.patch(120,1,core,[&](float u,float v){V q=in(u,0);q.z-=.07f*v;return q;});
  }
}

void take(int f,int w,int h){
  float t=f/FPS,q=(f/2*2)/FPS;                 // vật thể chuyển động theo nấc 15 hình/giây
  int beat=f/2;
  float run=travel(q),warm=ease(WARM_A,WARM_B,t),sleepy=ease(31,34,q);
  auto shake=[&](int i){return V(signedf(i,beat),signedf(i+99,beat),0)*(.006f+.02f*window(27,29,31,32,q));};
  Press s;
  factory(s,run);

  // ---- hàng trước: tế bào trên băng chuyền ----
  int k0=int(floorf((run-PATH)/SPACE)),k1=int(ceilf(run/SPACE));
  for(int k=k0;k<=k1;k++){
    float d=run-k*SPACE;if(d<0||d>PATH)continue;
    float spawn=k*SPACE,bad=ease(18.5f,25.5f,spawn),pick=randf(k+400);
    bool sick=pick<bad;
    if(!sick&&spawn>19&&randf(k+900)<.35f)continue;   // chỗ trống: ít tế bào khỏe hơn
    int m=((k%5)+5)%5,kind=m==0||m==2?0:m==1||m==3?1:2; // 0 hồng cầu, 1 bạch cầu, 2 tiểu cầu
    if(m==3)kind=0;
    V p=pathAt(d)+shake(k);
    float grow=ease(0,.45f,d)*(d>PATH-.5f?ease(PATH,PATH-.5f,d):1),roll=sinf(q*5+k)*.09f*(1-ease(SLOW_A,SLOW_B,q));
    if(sick){float r=.32f*grow;blastCell(s,Basis{p+Y*r}.roll(roll),V(r),k+50,.75f*(1-.8f*sleepy),V(.3f,0,0));continue;}
    if(d<GATE){float r=.27f*grow;
      gores(s,Basis{p+Y*r}.roll(-d/.6f),10,trainee,[&](V v){return v*r;},k,.4f,.05f);continue;}
    float pop=1-.45f*bell((d-GATE)/.22f)+.12f*bell((d-GATE-.5f)/.2f);
    float u=q-KIT[kind],hop=u>0&&u<2.6f?abs(sinf(pi*u/.65f))*.34f*(1-.25f*u):0;
    p.y+=hop;
    if(kind==0)redCell(s,Basis{p+Y*.33f}.pitch(1.02f).yaw(roll*2).roll(roll),.36f*pop*grow,k);
    else if(kind==1)whiteCell(s,Basis{p+Y*.36f}.roll(roll),.36f*pop*grow,k);
    else platelet(s,Basis{p+Y*.21f}.pitch(1.0f).yaw(q*.6f+k),.23f*pop*grow,k);
  }

  // ---- hàng sau: blast và các bản sao ----
  auto st=stations();
  for(int i=0;i<int(st.size());i++){
    if(q<st[i].born-.35f)continue;
    float e=i?ease(st[i].born-.35f,st[i].born+.35f,q):1,r=i?.36f:.43f,pull=0;
    for(auto&c:st)if(&c!=&st[0]&&c.parent==i)pull+=bell((q-c.born)/.28f); // thân kéo giãn khi phân chia
    V p=i?mix(st[st[i].parent].p,st[i].p,e)+Y*(.35f*sinf(pi*e)):st[0].p;
    float rise=i?1:ease(BUD_A,BUD_B,q),breathe=.025f*sinf(q*2.6f+i*1.3f)*(1-sleepy);
    p+=shake(i+700)*.6f+V(0,i?0:-.62f*(1-rise),0);
    float grow=i?.45f+.55f*e:.72f+.28f*rise;
    V size=V(r*(1+.16f*pull-breathe),r*(1-.1f*pull+breathe),r)*grow;
    float blink=1-.95f*bell((fract(q/3.7f+randf(i+2)*(i>0))-.86f)*24);
    float open=(i?.8f:mix(.35f,1.f,ease(.8f,2.4f,q)))*blink*(1-.8f*sleepy);
    float gx=i?.4f*sinf(q*.9f+i*2):mix(.0f,.95f*sinf((q-4.2f)*1.7f),window(3.8f,4.6f,8,9,q));
    blastCell(s,Basis{p+Y*(size.y-.36f)}.yaw(.35f*gx).roll(.05f*sinf(q*1.7f+i)*(1-sleepy)),size,i,open,V(gx,i?0:.45f*warm-.4f*window(3.8f,4.6f,8,9,q),0));
  }
  { // nụ giấy mở ra quanh blast đầu tiên
    float o=ease(BUD_A,BUD_B-.2f,q);V c=st[0].p-Y*.38f;
    for(int j=0;j<9;j++){float a=tau*(j+.5f)/9;V out=xz(a),sd=cross(Y,out);
      s.patch(4,5,(j%2?rose:trainee)*1.02f,[&](float u,float v){
        float lean=mix(-.38f,.52f,o)*v+mix(.25f,-.05f,o)*sinf(pi*v),wd=.2f*sinf(pi*(.22f+.76f*v));
        return c+out*(.42f+.5f*lean)+Y*(mix(.98f,.3f,o)*v)+sd*((u*2-1)*wd)+out*(.05f*(1-abs(2*u-1)));},false,false,true);
    }
  }

  // Bản đồ bóng riêng: chỉ máy móc và tế bào đổ bóng, vỏ xương không che nắng.
  Raster cast(16,16);Camera none;none.look(V(0,0,60),O);
  Sun sun{unit(V(-.55f,.85f,.95f)),V(0,-.3f,0),13.5f,min(2000,int(w*1.9f)),.012f};
  cast.draw(s,none,sun);
  bone(s);
  Lens l(w,h);
  // Máy quay: cận -> cổng -> xuôi dây chuyền -> cận phân chia -> toàn cảnh
  struct K{V aim;float span;};
  K near{V(-.35f,3.12f,-.2f),2.75f},gate{V(.1f,2.7f,0),4.6f},down{V(0,-.9f,0),4.9f},split{V(-.05f,2.75f,0),4.1f},wide{V(0,.95f,0),6.3f};
  auto go=[](K a,K b,float u){return K{mix(a.aim,b.aim,u),mix(a.span,b.span,u)};};
  K c=go(near,gate,ease(PULL_A,PULL_B,t));
  c=go(c,down,ease(8.2f,14,t));c=go(c,split,ease(FOCUS_A,FOCUS_B,t));c=go(c,wide,ease(WIDE_A,WIDE_B,t));
  c.span*=1-.035f*step(0,3.6f,t)-.05f*ease(33,40,t);
  V eye=c.aim+V(-1.1f+.5f*sinf(t*.13f),1.9f,14);
  if(t>CARD_A){                                // tờ giấy trượt phủ khung hình
    V z=unit(c.aim-eye),x=unit(cross(z,Y)),y=cross(x,z);float u=ease(CARD_A,CARD_B,t);
    float hh=c.span*.5f*h/w*(10/len(c.aim-eye));V o=eye+z*10-y*(hh*2.3f*(1-u));
    s.block(o,x*(hh),y*(hh*1.12f),z*.03f,Ink(0xFBF1DE,CARD));
    s.block(o+y*(hh*1.12f),x*hh,y*.02f,z*.035f,Ink(0xC8423B,CARD));
    // Ba tế bào khỏe trên tờ giấy kết
    auto on=[&](float a,float b){return Basis{o+x*(a*hh)-y*(b*hh)-z*.5f,x,y,-z}.roll(.06f*sinf(q*2+a*5));};
    redCell(s,on(-.36f,.72f).pitch(1.05f),.42f,3);whiteCell(s,on(0,.70f),.42f,4);platelet(s,on(.35f,.74f).pitch(1.0f),.3f,2);
  }
  l.view(eye,c.aim,c.span);
  l.sun=sun;l.sun.resolution=1;
  V key=mix(V(1.02f,.9f,.76f),V(1.18f,.93f,.66f),warm),fill=mix(V(.37f,.42f,.48f),V(.45f,.41f,.38f),warm);
  float dim=1-.14f*window(26,31,32.5f,35,t);
  auto shader=[&](Sample a){
    float g=noise(a.p.x*70+a.p.z*31,a.p.y*70)+.6f*noise(a.p.x*23,a.p.y*160+a.p.z*40);
    if(a.m==CARD)return a.base*(.985f+.018f*g);
    V b=a.base*(1+.045f*g);
    float e=.5f/cast.smul;V o0=a.p+a.n*(1.4f/cast.smul),lx=cast.light.x*e,ly=cast.light.y*e;
    float sh=.25f*(cast.shadow(o0+lx+ly)+cast.shadow(o0-lx+ly)+cast.shadow(o0+lx-ly)+cast.shadow(o0-lx-ly));
    float wrap=sat((a.nl+.18f)/1.18f);
    V o=b*(fill*(1.05f-.75f*a.ao)*(.8f+.2f*a.n.y)+key*(wrap*mix(a.p.z<-1.3f&&t<CARD_A?.5f:.12f,1.f,sh)*(1-.3f*a.ao)));
    if(a.m==EDGE)o+=b*.1f;
    if(a.m==DARK)o+=V(1)*.5f*pow16(sat(dot(a.ref,unit(V(-.4f,.6f,.9f)))));
    else o+=b*.1f*pow4(1-sat(a.nv));
    return o*dim;
  };
  l.shoot(s,shader,[](V){return rgb(0x79AAA3);},.4f);
  if(t<CARD_A)l.lensblur(l.cam.focus,mix(30.f,12.f,sat((c.span-2.7f)/3)),.9f,9);
  l.f.halo(.1f+.12f*warm,.85f,.014f);
  l.print(.42f*(1-ease(CARD_A,CARD_B,t)),.008f,.86f,1.02f);
}
}

int main(int argc,char**argv){
  if(argc!=5)return 2;
  int w=atoi(argv[1]),h=atoi(argv[2]),f=atoi(argv[3]),n=atoi(argv[4]);
  for(int i=f;i<f+n;i++)shot::take(i,w,h);
}
