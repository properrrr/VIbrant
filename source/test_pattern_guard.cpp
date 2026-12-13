#include "pattern_guard.hpp"
#include <cassert>
#include <cstdio>
int main(){Handle a{1,2},b{3,4};assert(protect_pattern(a,a,1,1,2,true,false));assert(protect_pattern(a,a,2,2,4,true,false));assert(!protect_pattern(a,a,1,1,1,true,false));assert(!protect_pattern(a,a,2,1,3,true,false));assert(!protect_pattern(a,b,1,1,3,true,false));assert(!protect_pattern(a,a,1,1,3,false,false));assert(!protect_pattern(a,a,1,1,3,true,true));assert(!protect_pattern({},a,1,1,3,true,false));assert(expected_branch(0x5f75,false)&&!expected_branch(0x9066,false)&&expected_branch(0x9066,true));assert(prev_factory(1)==4&&prev_factory(4)==3&&prev_factory(0)==4);puts("PASS: pattern guard state, ownership, expected bytes, reverse cycle");}
