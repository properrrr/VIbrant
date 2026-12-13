#include "restore_check.hpp"
#include <cassert>
#include <cstdio>
int main(){Handle h{1,2},other{3,4};RestoreCheck c;c.arm(h,1,3,100);
assert(c.same(h,1,3,true,false));assert(!c.same(h,2,1,true,false));assert(!c.same(other,1,3,true,false));assert(!c.same(h,1,3,true,true));assert(!c.due(349));assert(c.observe(350,1)==RestoreAction::Retry);assert(c.observe(850,3)==RestoreAction::Match);assert(c.observe(1600,3)==RestoreAction::Match);assert(!c.due(5000));c.arm(h,1,2,0);assert(c.observe(250,0xffffffffu)==RestoreAction::Unconfirmed);assert(c.retries==0);assert(c.observe(750,4)==RestoreAction::Retry);assert(c.observe(1500,4)==RestoreAction::Unconfirmed);c.reset();assert(!c.due(10000));puts("PASS: bounded observed-mode restore; unknown, mismatch and cancellation");}
