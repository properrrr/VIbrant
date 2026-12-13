#include "retry.hpp"
#include <cassert>
#include <cstdio>
int main(){ContextRetry r;for(unsigned i=0;i<10000;i++)if(r.allow())r.result(false);assert(r.attempts+r.skipped==10000);assert(r.attempts>=1600&&r.attempts<=1700);assert(r.remaining<=7);while(!r.allow()){}r.result(true);assert(r.allow());r.result(true);assert(r.allow());puts("PASS: bounded variable retry, rejection reduction, success resets backoff");}
