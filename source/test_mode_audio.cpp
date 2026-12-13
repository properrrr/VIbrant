#include "state.hpp"
#include <cassert>
#include <cstdio>
struct Mock {Handle v{1,2};bool on=false,muted=false,restore=true;Handle driven(){return v;}bool exists(Handle){return true;}bool lights(Handle){return on;}bool sound(Handle){return on&&!muted;}void mute(Handle,bool b){muted=b;}void special(Handle,bool b){if(restore)on=b;}void log(const char*){} };
int main(){Mock g;State s;
 assert(!s.tick(g));g.on=true;assert(s.tick(g)&&s.stage==1);assert(!s.tick(g));
 g.muted=false;assert(!s.tick(g)&&g.muted); // manual audio blip, not a mode change
 g.on=false;assert(!s.tick(g)&&s.stage==2&&s.restoring);assert(s.tick(g)&&!s.restoring);assert(!s.tick(g));
 g.on=false;assert(!s.tick(g)&&s.stage==1&&s.returning);assert(s.tick(g));assert(!s.tick(g));
 g.on=false;assert(s.tick(g)&&s.stage==0);assert(!s.tick(g));
 g.on=true;assert(s.tick(g));g.restore=false;g.on=false;assert(!s.tick(g));assert(!s.tick(g));assert(!s.tick(g));assert(!s.tick(g)&&s.stage==0);
 g.on=true;assert(s.tick(g));g.on=false;assert(!s.tick(g));g.v={};assert(!s.tick(g));g.v={3,4};g.on=true;assert(!s.tick(g));assert(!s.tick(g));
 puts("PASS: four mode confirmations, no duplicate, blip, failure, entry or exit signals");}
