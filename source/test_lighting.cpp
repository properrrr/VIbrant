#include "lighting.hpp"
#include <cassert>
#include <cstdio>
#include <initializer_list>
#include <cmath>
int main(){
 auto r=color_for(true,1),blue=color_for(false,1),b2=color_for(true,2),w=color_for(false,2);assert(r.r==255&&r.b==12&&blue.b==255&&blue.r==12&&b2.b==255&&b2.r==12&&w.r==255&&w.g==255&&w.b==255);
 for(unsigned mode=1;mode<=5;++mode){unsigned half=mode==1?400:mode==2?500:mode==3?200:mode==4?600:480;unsigned rising=0;bool last=false;for(unsigned i=0;i<half*2;++i){auto p=pulse(i,mode),q=pulse(i+half*2,mode);assert(!(p.red&&p.blue));assert(p.red==q.red&&p.blue==q.blue);if(p.red&&!last)++rising;last=p.red;assert(!p.red||i<half);assert(!p.blue||i>=half);}assert(rising==(mode==1?2:mode==2?3:mode==5?4:1));}
 for(unsigned i=0;i<10000;++i){auto p=pulse(i,6);assert(p.red&&!p.blue);}
 FlashClock c,d;Handle a{1,2},b{3,4};assert(c.update(a,true,1000).red);assert(c.update(a,true,1400).blue);assert(d.update(b,true,1400).red);assert(c.update(a,true,1400,2).red);assert(c.update(a,true,1900,2).blue);assert(!c.update(a,false,2000,2).red);assert(c.update(a,true,2100,2).red);
 FlashClock steady;assert(steady.update(a,true,1000,6).red);assert(steady.update(a,true,9000,6).red);assert(!steady.update(a,false,9001,6).red);
 Bounds sedan{{-1,-2.6f,-0.4f,0},{1,2.5f,1.2f,0}},suv{{-1.25f,-3,-0.6f,0},{1.15f,3.2f,1.8f,0}},compact{{-.8f,-1.9f,-.4f,0},{.8f,1.8f,1.1f,0}},van{{-1.4f,-3.3f,-.8f,0},{1.4f,3.6f,2.3f,0}};
 assert(!valid_bounds({}));for(auto model:{sedan,suv,compact,van}){assert(valid_bounds(model));for(bool red:{false,true}){auto l=layout(model,red,.9f,.3f,1.6f),w=layout(model,red,.9f,.3f,2.2f);unsigned ground=0,roof=0,world=0;float cy=(model.lo.y+model.hi.y)*.5f;for(auto p:l.lamps){assert(red?p.x<model.lo.x:p.x>model.hi.x);assert(p.weight>0&&p.weight<=100);if(p.kind==LampKind::RoofFill){++roof;assert(p.z>model.hi.z);}else if(p.kind==LampKind::Ground){++ground;assert(p.z>=model.lo.z+(model.hi.z-model.lo.z)*.85f);assert(p.z<=model.hi.z+.081f);}else ++world;}assert(ground==2&&roof==1&&world==1);assert(std::abs((l.lamps[1].y+l.lamps[2].y)*.5f-cy)<.0001f);assert(red?w.lamps[1].x<l.lamps[1].x:w.lamps[1].x>l.lamps[1].x);}}
 for(unsigned i=0;i<1320;++i){auto p=pulse(i,7);assert(p.red!=p.blue);assert(p.red==((i%660)<330));}
 FrameCoverage f;assert(f.observe(100));assert(!f.observe(100));assert(f.observe(101));assert(f.observe(106));assert(f.unique==3&&f.duplicates==1&&f.missed==4&&f.maxGap==5);f.inactive();assert(f.observe(1000));assert(f.missed==4);assert(f.observe(2));assert(f.resets==1);FrameCoverage wrap;assert(wrap.observe(0xffffffffu));assert(wrap.observe(0));assert(wrap.missed==0);
 assert(frame_due(false,10,10));assert(!frame_due(true,10,10));assert(frame_due(true,10,11));assert(frame_due(true,0xffffffffu,0));
 // A rejected frame stays due, and acceptance suppresses duplicate draws.
 bool accepted=false;u32 attempted=0;for(int i=0;i<100;++i)assert(frame_due(accepted,attempted,42));accepted=true;attempted=42;assert(!frame_due(accepted,attempted,42));assert(frame_due(accepted,attempted,43));
 for(auto model:{sedan,suv,compact,van})for(bool red:{false,true}){
  auto pair=exterior_pair(model,red,1.5f,1.6f);unsigned total=0;
  for(auto lamp:pair.lamps){assert(lamp.kind==LampKind::World);assert(red?lamp.x<=model.lo.x-1.5f:lamp.x>=model.hi.x+1.5f);assert(lamp.z>model.hi.z);total+=lamp.weight;}
  assert(total==100);assert(pair.lamps[0].y>pair.lamps[1].y);
 }
 assert(phase_intensity(400,true,1,115)==400);assert(phase_intensity(400,false,1,115)==460);assert(phase_intensity(400,true,2,115)==460);assert(phase_intensity(400,false,2,115)==400);assert(phase_intensity(500,false,1,150)==750);assert(phase_intensity(0,false,1,115)==0);assert(phase_intensity(600,true,1,104)==600);assert(phase_intensity(600,false,1,104)==624);assert(phase_intensity(800,false,1,150)==1200);assert(phase_intensity(1200,false,1,104)==1200);assert(phase_intensity(1000,false,1,104)==1040);
 for(auto model:{sedan,suv,compact,van})for(bool red:{false,true}){auto old=exterior_pair(model,red,1.5f,1.6f),wide=exterior_pair(model,red,1.5f,1.6f,.75f);assert(wide.lamps[0].y>old.lamps[0].y&&wide.lamps[1].y<old.lamps[1].y);assert(wide.lamps[0].y<model.hi.y&&wide.lamps[1].y>model.lo.y);assert(wide.lamps[0].x==old.lamps[0].x&&wide.lamps[0].z==old.lamps[0].z);assert(wide.lamps[0].weight+wide.lamps[1].weight==100);}
 for(auto model:{sedan,suv,compact,van})for(bool red:{false,true}){
  auto old=exterior_pair(model,red,1.5f,1.6f,.75f),corner=exterior_pair(model,red,1.5f,1.6f,1.25f);
  assert(corner.lamps[0].y>model.hi.y&&corner.lamps[1].y<model.lo.y);
  for(unsigned i=0;i<2;++i){assert(corner.lamps[i].x==old.lamps[i].x&&corner.lamps[i].z==old.lamps[i].z&&corner.lamps[i].weight==50);}
 }
 puts("PASS: five pattern sequences, per-car clocks, weighted exterior geometry on compact/sedan/SUV/van");
}
