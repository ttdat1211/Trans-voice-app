// Nhà máy tủy xương khổ ngang (A01), phát triển từ bản dọc của S2: hai tầng băng chuyền trong khoang xương.
#pragma once
#include "../chung/giay.hpp"
namespace nhamay{
using namespace giay;
constexpr float BX=4.5f,LEN=2*BX,HOP=2.2f,GAP=2.65f,TOP=.55f,SPACE=.95f,LEDGE=.66f,GATE=5.f,PATH=2*LEN+HOP;
constexpr int TIERS=2;
inline float beltY(int i){return TOP-GAP*i;}
inline V pathAt(float s){
  int i=0;if(s>LEN+HOP){s-=LEN+HOP;i=1;}
  float side=i?-1:1;if(s<=LEN||i)return V(side*(s-BX),beltY(i),.35f);
  float t=(s-LEN)/HOP;return V(side*(BX+.5f*sinf(pi*t)),beltY(i)+.25f*sinf(pi*min(1.f,t*2))*(1-t)-GAP*t*t,.35f);
}
struct Spot{V p;int parent;};
inline const vector<Spot>&spots(){             // chỗ blast đứng trên bệ sau: lan dần từ con đầu tiên
  static vector<Spot> v;if(v.size())return v;
  vector<V> c;for(int b=0;b<2;b++)for(int k=0;k<11;k++)c.push_back(V(-3.9f+.78f*k,beltY(b)+LEDGE,-.5f));
  V o=c[3];sort(c.begin(),c.end(),[&](V a,V b){return len2(a-o)<len2(b-o);});
  for(auto&p:c){int best=0;for(int i=0;i<int(v.size());i++)if(len2(v[i].p-p)<len2(v[best].p-p))best=i;v.push_back({p,best});}
  return v;
}
inline V standAt(int k){return spots()[k].p;}
inline int parentOf(int k){return spots()[k].parent;}
inline void factory(Press&s,float run){
  for(int i=0;i<TIERS;i++){
    float y=beltY(i),side=i%2?-1:1;
    s.box(V(0,y-.06f,.35f),V(LEN+.1f,.07f,.92f),navy);s.box(V(0,y-.3f,.35f),V(LEN-.2f,.34f,.7f),tan_);
    s.box(V(0,y-.115f,.815f),V(LEN+.12f,.03f,.02f),core);s.box(V(0,y-.475f,.7f),V(LEN-.16f,.03f,.05f),core);
    for(int j=0;j<19;j++){Basis b=Basis{V(-4.24f+.471f*j,y-.29f,.74f)}.roll(-side*run/.13f);
      s.ring(b.p,b.x,b.y,0,.135f,0,tau,.05f,j%2?cream:rose,16);s.box(b,V(0,0,.035f),V(.22f,.035f,.02f),navy);s.box(b,V(0,0,.035f),V(.035f,.22f,.02f),navy);}
    int m=int(LEN/.38f);for(int j=0;j<m;j++){float x=fract((j*.38f+run)/(m*.38f))*(m*.38f)-BX;s.box(V(side*x,y-.018f,.35f),V(.05f,.022f,.9f),core*.93f);}
    s.box(V(0,y+LEDGE-.42f,-.5f),V(LEN+.35f,.09f,.75f),cream*.95f);s.box(V(0,y+LEDGE-.75f,-.56f),V(LEN+.25f,.58f,.6f),rose*.9f);
    for(int j=0;j<34;j++)s.box(Basis{V(-4.45f+.27f*j,y+LEDGE-.62f,-.24f)}.roll(pi/4),O,V(.1f,.1f,.02f),j%2?cream:tan_);
    for(int j=0;j<4;j++){float x=-3.9f+2.6f*j;s.box(V(x,y-.85f,.1f),V(.14f,.8f,.14f),cream*.9f);}
  }
  auto rail=[&](float u,float o){V q=pathAt(LEN+u*HOP);return q+V(o+.36f*sinf(pi*min(1.f,u*1.15f)),-.05f-.06f*u,0);};
  s.patch(14,2,cream,[&](float u,float v){V q=rail(u,.06f);q.z=-.05f+.8f*v;return q;});
  s.patch(14,1,core,[&](float u,float v){V q=rail(u,.06f+.05f*v);q.z=.76f;return q;});
  float y=beltY(0),hx=-BX-.25f;                // phễu nguyên liệu
  s.box(V(hx,y+.42f,.35f),V(.5f,1.05f,1.05f),teal*.72f);s.box(V(hx+.26f,y+.38f,.35f),V(.03f,.8f,.8f),dark);s.box(V(hx,y+.97f,.35f),V(.6f,.06f,1.15f),core);
  float gx=GATE-BX;                            // cổng tốt nghiệp
  for(float z:{-.18f,.88f})s.box(V(gx,y+.42f,z),V(.42f,.95f,.09f),yellow);
  s.box(V(gx,y+.95f,.35f),V(.5f,.2f,1.24f),red);s.box(V(gx,y+1.06f,.35f),V(.56f,.03f,1.3f),core);
  for(int j=0;j<5;j++)s.box(Basis{V(gx-.16f+.08f*j,y+.95f,.985f)}.roll(pi/4),O,V(.045f,.045f,.02f),core);
  Basis hat=Basis{V(gx,y+1.25f,.45f)}.pitch(.28f).yaw(.5f);
  s.box(hat,V(0,-.08f,0),V(.24f,.16f,.24f),navy);s.box(hat,V(0,.02f,0),V(.52f,.035f,.52f),navy);s.box(hat,V(0,.045f,0),V(.05f,.02f,.05f),yellow);
  s.rod(hat.at(0,.05f,0),hat.at(.24f,.045f,.24f),.012f,yellow,5);s.rod(hat.at(.24f,.045f,.24f),hat.at(.25f,-.16f,.26f),.02f,yellow,5);
}
inline void bone(Press&s){                     // không đổ bóng
  s.quad(V(-14,-9,-1.75f),V(14,-9,-1.75f),V(14,9,-1.75f),V(-14,9,-1.75f),teal);
  for(int i=0;i<64;i++){float r=.32f+.4f*randf(i+3);V p={-7.f+14.f*(i+randf(i+90))/64,-3.7f+7.4f*randf(i+50),-1.6f+.16f*randf(i+7)};
    s.ring(p,X,Y*(.8f+.3f*randf(i+12)),r,r+.12f,0,tau,.05f,i%3?cream*.93f:teal*1.12f,28);}
  for(int k=0;k<3;k++){float z=.95f-.62f*k,W=6.35f-.17f*k,H=3.35f-.17f*k;Ink c=k==0?cream:k==1?rose*1.12f:tan_*1.1f;
    auto in=[&](float u,float o){float a=u*tau;V d=xy(a);return V(signpow(d.x,.5f)*(W+o+.09f*sinf(5*a+k*2)),signpow(d.y,.55f)*(H+o+.08f*sinf(9*a+k))-.25f,z);};
    s.patch(150,1,c,[&](float u,float v){return in(u,v*7);});s.patch(150,1,core,[&](float u,float v){V q=in(u,0);q.z-=.07f*v;return q;});}
}
}
