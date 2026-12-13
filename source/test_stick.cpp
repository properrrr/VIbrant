#include "stick.hpp"
#include <cassert>
#include <cstdio>
struct Mock {float up=0,down=0;int disabled=0,debounced=0;float read(u32 a){assert(a==vehicle_up||a==vehicle_down);return a==vehicle_up?up:down;}void disable(u32 a){assert(a==vehicle_ud);++disabled;}void debounce(u32 a){assert(a==vehicle_ud);++debounced;}};
int main(){Mock p;hold_stick(p);assert(p.disabled==1&&p.debounced==0);p.up=.2f;hold_stick(p);assert(p.disabled==2&&p.debounced==1);p.up=.8f;p.down=-.8f;hold_stick(p);assert(p.disabled==3&&p.debounced==2);p.up=0;p.down=.8f;hold_stick(p);assert(p.disabled==3&&p.debounced==2);p.down=0;hold_stick(p);assert(p.disabled==4&&p.debounced==2);puts("PASS: neutral/up/negative down-axis/down/release routing");}
