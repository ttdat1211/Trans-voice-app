// Mẫu cảnh: một quả cầu phát sáng trôi trên nền tối, sáng dần theo thời gian.
// Thay cảnh này bằng cảnh thật, học kỹ thuật từ phong cách đã chọn.
// Renderer: Lens/Press từ C++ 3D Styles (MIT, petergpt/cpp-3d-styles).
// Chạy: ./shot WIDTH HEIGHT FIRST COUNT  -> khung hình RGB24 ra stdout
#include "bench.hpp"

namespace shot{
// ---- Mốc thời gian (khung hình). sound.py và timeline.json dùng cùng mốc. ----
constexpr float GLOW_A=48, GLOW_B=240;

enum{GROUND,ORB};
Ink ground(0x1b2433,GROUND),orb(0x7fd4ff,ORB);

void take(int f,int w,int h){
  float sec=f/24.f,g=ease(GLOW_A,GLOW_B,f);
  Press s;
  s.patch(20,20,ground,[](float u,float v){return V(16*u-8,-1.2f,8-16*v);});
  V c={.4f*sinf(sec*.5f),.15f*sinf(sec*1.3f),0};
  s.ball(c,V(.9f),orb,48,32);

  Lens l(w,h);
  l.view(V(0,1.2f,9),V(0,0,0),5.2f);
  l.light({-.5f,1,.4f},V(0,0,0),12);
  auto shader=[&](Sample a){
    float rim=powf(1-sat(a.nv),2.f),light=.3f+.6f*sat(a.nl)*a.sh;
    if(a.m==ORB)return a.base*(.15f+.5f*light+(1.2f+1.5f*g)*rim)+V(1)*.4f*pow16(sat(dot(a.ref,l.sun.dir)));
    return a.base*light*(1-.4f*a.ao)+V(.2f,.5f,.7f)*g*.4f*expf(-len2(a.p-V(c.x,-1.2f,c.z))*.5f);
  };
  l.shoot(s,shader,[](V){return V(.01f,.015f,.03f);});
  l.lensblur(l.cam.focus,10,1.f,6);
  l.f.halo(.1f+.15f*g,.7f,.012f);
  l.print(.5f,.008f,.84f,1.f);
}
}

int main(int argc,char**argv){
  if(argc!=5)return 2;
  int w=atoi(argv[1]),h=atoi(argv[2]),f=atoi(argv[3]),n=atoi(argv[4]);
  for(int i=f;i<f+n;i++)shot::take(i,w,h);
}
