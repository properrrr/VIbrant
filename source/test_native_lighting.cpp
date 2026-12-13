#include "native_lighting.hpp"
#include <cassert>
#include <cstdio>
int main(){
 Handle a{1,2},b{3,4};FactoryChoice c;
 assert(!c.due(a,1,true,false,100,2));assert(!c.due(a,1,true,false,349,2));assert(c.due(a,1,true,false,350,2)==2);assert(!c.due(a,1,true,false,500,2));
 assert(!c.due(a,2,true,true,600,2));assert(!c.due(a,2,true,false,650,2));assert(c.due(a,2,true,false,900,2)==1);assert(!c.due(a,1,true,true,950,2));assert(!c.due(a,1,true,false,1000,2));assert(c.due(a,1,true,false,1250,2)==2);assert(!c.due(a,0,false,false,1300,2));
 assert(!c.due(b,1,true,false,1400,0));assert(!c.due(b,1,true,false,1650,0));assert(!c.due(b,1,true,false,1900,2));assert(valid_factory_pattern(5)==0);
 unsigned reads=0;FlagMemo memo;auto f=[&]{++reads;return true;};assert(memo.get(a,0,f));assert(memo.get(a,124,f));assert(reads==1);assert(memo.get(a,125,f));assert(reads==2);assert(!memo.get(b,125,[]{return false;}));assert(!memo.get(b,200,f));assert(reads==2);
 unsigned calls=0;assert(any_factory_pattern([&](u32 h){++calls;return h==factory_patterns[3];}));assert(calls==3);assert(!any_factory_pattern([](u32){return false;}));
 puts("PASS: once-per-stage factory request, transition guard, bounded flag fallback, pattern validation");
}
