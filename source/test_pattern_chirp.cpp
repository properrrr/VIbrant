#include "pattern_chirp.hpp"
#include <cassert>
#include <cstdio>
int main(){
 Handle a{1,2}, b{3,4}; PatternChirp c;
 assert(!c.confirmed(2)); c.arm(a,2,2,100);assert(!c.pattern);
 c.arm(a,2,3,100);assert(c.valid(a,1,3,true,false,200));assert(!c.confirmed(2));assert(!c.confirmed(0xffffffffu));assert(c.confirmed(3));assert(!c.confirmed(3));
 c.arm(a,3,4,100);assert(!c.valid(a,2,4,true,false,200));assert(!c.confirmed(4));
 c.arm(a,3,4,100);assert(!c.valid(b,1,4,true,false,200));
 c.arm(a,3,4,100);assert(!c.valid(a,1,4,true,false,2601));
 c.arm(a,3,4,100);assert(!c.valid(a,1,4,false,false,200));
 c.arm(a,3,4,100);assert(!c.valid(a,1,4,true,true,200));
 c.arm(a,2,3,100);c.arm(a,3,4,120);assert(!c.confirmed(3));assert(c.confirmed(4));
 puts("PASS: one-shot confirmed keyboard chirp, cancellation, expiration, replacement, no same-pattern sound");
}
