#include "entity_range.hpp"
#include <cassert>
#include <cstdio>
struct Mock { unsigned calls=0;Handle last{};float value=0;bool alive=true;bool exists(Handle){return alive;}void range(Handle h,float v){++calls;last=h;value=v;}void log(const char*){} };
int main(){Mock g;EntityRange r;Handle a{1,2},b{3,4};r.tick(g,a,false,2,1);assert(!g.calls);r.tick(g,a,true,2,1);assert(g.calls==1&&g.last==a&&g.value==2);for(int i=0;i<100;++i)r.tick(g,a,true,2,1);assert(g.calls==1);r.tick(g,a,false,2,1);assert(g.calls==2&&g.value==1);r.tick(g,a,true,2,1);r.tick(g,b,true,2,1);assert(g.calls==5&&g.last==b&&r.applies==3&&r.resets==2);g.alive=false;r.tick(g,{},false,2,1);assert(g.calls==5&&!r.applied.valid());puts("PASS: apply once, no repeated writes, off/vehicle-change reset, vanished entity handling");}
