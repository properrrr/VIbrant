#include "state.hpp"
#include <cassert>
#include <cstdio>
struct Mock {Handle vehicle{1,2};bool on=false,muted=false,restore=true;
Handle driven(){return vehicle;}bool exists(Handle){return true;}bool lights(Handle){return on;}bool sound(Handle){return on&&!muted;}void mute(Handle,bool b){muted=b;}void special(Handle,bool b){if(restore)on=b;}void log(const char*){} };
int main(){Mock g;State s;s.tick(g);assert(g.muted&&s.stage==0);g.on=true;s.tick(g);assert(g.on&&g.muted&&s.stage==1);g.on=false;s.tick(g);assert(g.on&&!g.muted&&s.stage==2);s.tick(g);g.on=false;s.tick(g);assert(g.on&&g.muted&&s.stage==1&&s.returning);s.tick(g);g.on=false;s.tick(g);assert(!g.on&&g.muted&&s.stage==0&&!s.returning);g.vehicle={};s.tick(g);assert(!g.muted);g.vehicle={3,4};s.tick(g);g.on=true;s.tick(g);g.restore=false;g.on=false;s.tick(g);s.tick(g);s.tick(g);s.tick(g);assert(g.muted&&s.stage==0);g.on=true;s.tick(g);g.muted=false;s.tick(g);assert(g.muted);puts("PASS: four-step pursuit return, exit cleanup, restoration failure, immediate remute on next accepted tick");}
