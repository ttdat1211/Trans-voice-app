// "Ung thư máu bắt đầu như thế nào?" — 45 s vertical educational short.
// Dark-field view of blood cells drifting up from the marrow. One abnormal
// white cell appears, divides again and again, and its descendants crowd the
// healthy cells out of the field. Then the picture softens to warm light for
// the closing message.
//
// Renderer: Lens/Press from C++ 3D Styles (MIT, petergpt/cpp-3d-styles).
// Build:   clang++ -O3 -ffast-math -std=c++20 -I <styles src/96> cells.cpp -o cells
// Run:     ./cells WIDTH HEIGHT FIRST COUNT  > raw rgb24 frames on stdout
#include "bench.hpp"

namespace cells{
constexpr int FRAMES=1080; // 45 s at 24 fps

// ---- One edit clock (frames). sound.py and captions use the same beats. ----
constexpr float SPLIT0=372,SPLIT_GAP=34;   // first abnormal division, then every 34 frames
constexpr int GENS=6;                       // 2^6 = 64 abnormal cells
constexpr float CROWD_A=440,CROWD_B=720;   // healthy cells leave the field
constexpr float SOFT_A=744,SOFT_B=800;     // picture softens for the signs list
constexpr float WARM_A=880,WARM_B=980;     // warm light for the closing message

enum{RBC,WBC,PLT,ABN};

// ---------- the shared cell kit ----------
// Red cell: biconcave disc (Evans–Fung profile), radius r.
void redCell(Press&s,Basis b,float r,Ink ink){
  s.patch(28,14,ink,[&](float u,float v){
    float th=u*tau,ph=v*pi,rho=sinf(ph),c=cosf(ph);
    float h=.5f*r*sqrtf(max(0.f,1-rho*rho))*(.207f+2.003f*rho*rho-1.123f*rho*rho*rho*rho);
    return b.at(r*rho*cosf(th),copysignf(h,c),r*rho*sinf(th));
  },true);
}
// Round lumpy cell (white cell, abnormal cell, platelet when flattened).
void lumpy(Press&s,Basis b,V size,float bump,int seed,Ink ink,int U=26,int H=16){
  s.patch(U,H,ink,[&](float u,float v){
    float th=u*tau,ph=v*pi;
    V d={sinf(ph)*cosf(th),cosf(ph),sinf(ph)*sinf(th)};
    float k=1+bump*(noise3(d*2.6f+V(seed*7.1f,seed*3.3f,seed*1.7f))-.5f)*2;
    return b.at(d.x*size.x*k,d.y*size.y*k,d.z*size.z*k);
  },true);
}

// ---------- abnormal lineage ----------
struct Abn{V p;float grow;int id;};
vector<Abn> lineage(float f){
  vector<Abn> c;
  if(f<SPLIT0-60)return c;
  c.push_back({V(.2f,.4f,0),ease(SPLIT0-60,SPLIT0-30,f),1});
  for(int g=1;g<=GENS;g++){
    float t=SPLIT0+(g-1)*SPLIT_GAP;
    if(f<t)break;
    float e=ease(t,t+24,f),sep=.5f*e;
    vector<Abn> next;
    for(auto&a:c){
      int id=a.id;
      float az=tau*randf(id*13+g),el=.5f*(randf(id*7+g*3)-.5f);
      V d=unit(V(cosf(az),sinf(az),el));
      next.push_back({a.p+d*sep,1,id*2});
      next.push_back({a.p-d*sep,1,id*2+1});
    }
    c.swap(next);
    // Relax overlaps so the clump grows outward like a real crowd.
    for(int it=0;it<6;it++)for(size_t i=0;i<c.size();i++)for(size_t j=i+1;j<c.size();j++){
      V d=c[j].p-c[i].p;d.z*=1.8f;float l=len(d),m=.86f*e+.2f;
      if(l<m&&l>1e-4f){V push=d*(.5f*(m-l)/l);push.z*=.4f;c[i].p-=push;c[j].p+=push;}
    }
    // Keep the clump inside the field and close to the focal plane.
    for(auto&a:c){a.p.x=clamp(a.p.x,-3.f,3.f);a.p.y=clamp(a.p.y,-5.f,5.4f);a.p.z=clamp(a.p.z,-1.2f,1.2f);}
  }
  return c;
}

// ---------- healthy stream ----------
struct Healthy{int kind;V p;Basis b;float alpha;};
vector<Healthy> stream(float f,const vector<Abn>&abn){
  vector<Healthy> out;
  float sec=f/24.f,crowd=ease(CROWD_A,CROWD_B,f);
  const int N=120;
  for(int i=0;i<N;i++){
    int kind=i<84?RBC:i<98?WBC:PLT;
    float speed=(kind==PLT?.62f:kind==WBC?.38f:.5f)*(.8f+.4f*randf(i+11));
    float span=15,phase=span*randf(i+3);
    float travel=phase+speed*sec,k=floorf(travel/span);
    float y=-7.5f+fmodf(travel,span);
    // A cell that entered after the crowd passed its threshold never shows up.
    float entry=(k*span-phase)/speed*24;
    float thr=.15f+.8f*randf(i+77);
    if(ease(CROWD_A,CROWD_B,max(0.f,entry))>thr&&k>0)continue;
    if(crowd>thr+.12f)continue; // already-visible cells drift away too
    float leave=sat((crowd-thr)/.12f);
    V p={-3.7f+7.4f*randf(i+5,int(k))+.35f*sinf(sec*.6f+i),y,-2.6f+4.6f*randf(i+19,int(k))};
    // Abnormal clump shoulders healthy cells aside.
    for(auto&a:abn){
      V d=p-a.p;d.z*=.6f;float l=len(d),m=.95f;
      if(l<m&&l>1e-4f)p+=d*((m-l)/l)*.9f;
    }
    p.x+=copysignf(3.5f*leave*leave,p.x);
    Basis b=Basis{p}.pitch(1.1f*randf(i+31)+sec*(.3f+.4f*randf(i+41))).roll(sec*(.2f+.3f*randf(i+43))+i);
    out.push_back({kind,p,b,1});
  }
  return out;
}

Ink redInk(0xd8402e,RBC),whiteInk(0xcfe0ff,WBC),plateInk(0xffc86a,PLT),abnInk(0xb07cff,ABN);

void take(int f,int w,int h){
  float sec=f/24.f;
  auto abn=lineage(f);
  auto healthy=stream(f,abn);
  Press s;
  for(auto&c:healthy){
    if(c.kind==RBC)redCell(s,c.b,.33f,redInk);
    else if(c.kind==WBC)lumpy(s,c.b,V(.42f),.07f,int(c.p.x*100),whiteInk);
    else lumpy(s,c.b,V(.11f,.05f,.09f),.18f,int(c.p.y*100),plateInk,14,8);
  }
  for(auto&a:abn){
    float r=.47f*(.25f+.75f*a.grow)*(1+.03f*sinf(sec*2.1f+a.id));
    Basis b=Basis{a.p}.yaw(a.id*.7f+sec*.15f).pitch(a.id*.3f);
    lumpy(s,b,V(r,r*.93f,r),.11f,a.id,abnInk,28,18);
  }

  Lens l(w,h);
  // Gentle push towards the first abnormal cell, then back out to see the crowd.
  float in=ease(300,380,f)*(1-ease(470,640,f));
  V aim={.2f*in,.4f*in+.15f*sinf(sec*.1f),0};
  l.view(aim+V(0,0,14),aim,7.2f-2.4f*in,0);
  l.light({-.5f,.8f,.6f},V(0,0,0),14,1); // no shadow map: dark-field light has none
  float warm=ease(WARM_A,WARM_B,f);
  V tint=mix(V(1,1,1),V(1.15f,.92f,.68f),warm);
  auto shader=[&](Sample a){
    float rim=powf(1-sat(a.nv),2.2f),rim3=rim*rim*rim/max(rim,1e-3f);
    float spec=pow16(sat(dot(a.ref,l.sun.dir)));
    V c=a.base,o;
    if(a.m==RBC) o=c*(.1f+.18f*sat(a.nl))+c*1.7f*rim+V(1,.75,.6)*.35f*rim3+V(1)*.25f*spec;
    else if(a.m==WBC){
      float g=noise(a.p.x*26+a.p.z*9,a.p.y*26);
      o=c*(.08f+.22f*g)+c*1.4f*rim+V(1)*.2f*spec;
    }
    else if(a.m==PLT) o=c*(.35f+1.6f*rim)+V(1)*.3f*spec;
    else{
      float g=noise(a.p.x*14,a.p.y*14+a.p.z*7);
      o=c*(.2f+.25f*g)+c*1.6f*rim+V(.9,.6,1)*.3f*rim3+V(1)*.25f*spec;
    }
    return o*tint;
  };
  l.shoot(s,shader,[&](V v){
    return mix(V(.006f,.01f,.022f),V(.05f,.025f,.008f),warm);
  },0);
  l.lensblur(14,26,.9f,12);
  // Rack the picture soft for the signs list and the ending.
  float soft=ease(SOFT_A,SOFT_B,f);
  if(soft>0){
    Frame b=l.f;int r=max(1,int(w*.018f*soft));b.blur(r);b.blur(r);
    for(size_t i=0;i<b.pix.size();i++)l.f.pix[i]=mix(l.f.pix[i],b.pix[i]*(1-.35f*soft),soft);
  }
  // Warm glow rising from below at the end.
  if(warm>0)for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    float d=sq((x-.5f*w)/w)+sq((y-.78f*h)/h*1.3f);
    l.f.at(x,y)+=V(.55f,.32f,.12f)*warm*.55f*expf(-d*6);
  }
  l.f.halo(.18f,.6f,.012f);
  l.print(.55f,.01f,.84f,1.05f);
}
}

int main(int argc,char**argv){
  if(argc!=5)return 2;
  int w=atoi(argv[1]),h=atoi(argv[2]),f=atoi(argv[3]),n=atoi(argv[4]);
  for(int i=f;i<f+n;i++)cells::take(i,w,h);
}
