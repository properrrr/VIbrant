#include "cache.hpp"
#include <cassert>
#include <cstdio>
int main(){
 TickQueries q;Handle a{1,2},b{1,3};unsigned calls=0;bool lit=false;
 auto read=[&]{++calls;return lit;};
 assert(!q.get(a,2,read));assert(!q.get(a,2,read));assert(calls==1);
 lit=true;q.invalidate(a);assert(q.get(a,2,read));assert(calls==2);
 assert(q.get(b,2,read));assert(calls==3);assert(q.get(a,1,read));assert(calls==4);
 q.begin();lit=false;assert(!q.get(a,2,read));assert(calls==5);
 assert(!q.get({},2,read));assert(calls==5);
 q.begin();for(unsigned i=1;i<=5;++i)q.get({i,99},2,read);assert(calls==10);
 // Full cache falls back to uncached queries, never aliases stale entries.
 TickQueries full;unsigned probes=0;auto value=[&]{++probes;return true;};
 for(unsigned i=1;i<=16;++i)assert(full.get({i,10},1,value));
 assert(full.used==16&&probes==16);
 assert(full.get({17,10},1,value)&&full.get({17,10},1,value)&&probes==18);
 full.invalidate({1,10});assert(full.get({1,10},1,value)&&probes==19);
 assert(full.get({1,10},1,value)&&probes==19);
 full.begin();assert(full.used==0);assert(full.get({1,10},1,value)&&probes==20);
 GeometryMemo g;Bounds out{};unsigned resolves=0;bool good=true;
 auto get=[&](Bounds& v){++resolves;v.lo={-1,-2,-.5f,0};v.hi={1,2,1.5f,0};return good;};
 assert(g.get(a,100,out,get));assert(g.get(a,599,out,get));assert(resolves==1);
 assert(g.get(a,600,out,get));assert(resolves==2);assert(g.get(b,601,out,get));assert(resolves==3);
 g.reset();good=false;assert(!g.get(b,602,out,get));assert(!g.get(b,603,out,get));assert(resolves==5);
 assert(tick_delay(true,false)==12&&tick_delay(false,true)==12&&tick_delay(false,false)==40);
 puts("PASS: per-tick cache, write invalidation, full handle, expiry, reset, invalid bounds and idle cadence");
}
