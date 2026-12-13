#include "ai.hpp"
#include <cassert>
#include <cstdio>
#include <initializer_list>
int main(){EmergencyMemo m; Handle a{1,2},b{1,3};unsigned q=0;bool v=false;
 auto f=[&]{++q;return v;};assert(!m.get(a,0,f));v=true;assert(!m.get(a,1999,f));assert(q==1);assert(m.get(a,2000,f));assert(m.get(b,2000,f));assert(q==3);assert(!m.get({},2000,f));
 EmergencyMemo neg;unsigned n=0;
 assert(!neg.cachedNegative(a,0));assert(!neg.get(a,100,[&]{++n;return false;}));
 assert(neg.cachedNegative(a,2099)&&n==1);assert(!neg.cachedNegative(b,2099));
 assert(!neg.cachedNegative(a,2100));assert(neg.get(a,2100,[&]{++n;return true;}));
 assert(!neg.cachedNegative(a,2101)&&n==2);assert(!neg.cachedNegative({},2101));
 assert(!distant_lighting(false,29*29,25));assert(distant_lighting(false,30*30,25));
 assert(distant_lighting(true,20*20,25));assert(!distant_lighting(true,19*19,25));
 assert(!distant_lighting(false,54*54,50));assert(distant_lighting(false,55*55,50));assert(distant_lighting(true,46*46,50));assert(!distant_lighting(true,44*44,50));assert(!distant_lighting(true,100*100,0));
 AITracker t;Handle h[]={a,b};t.replace(h,2);t.cars[1].far=true;Handle swapped[]={b,a};t.replace(swapped,2);assert(t.cars[0].far&&!t.cars[1].far);
 Bounds bounds{{-1,-2,-.5f,0},{1,2,1.5f,0}};for(bool red:{true,false}){auto pair=exterior_pair(bounds,red,1.5f,1.6f,1.25f);auto one=combined_exterior(pair);assert(one.x==pair.lamps[0].x&&one.z==pair.lamps[0].z&&one.y==0&&one.weight==100);assert(phase_intensity(800,red,1,104)*one.weight/100==2*(phase_intensity(800,red,1,104)*pair.lamps[0].weight/100));}
 puts("PASS: classification memo, LOD hysteresis, handle retention and combined emitter intensity");}
