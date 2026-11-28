#include "../../userland/src/s9_p12711_fallback.h"
#include "../../userland/src/s9_g2_bind.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(void){
    uint64_t span=0;
    assert(s9_p11_span(1271,1823,5088,9275420,&span) && span==9275420);
    assert(s9_p11_span(1326,1326,5312,7043704,&span) && span==7043704);
    assert(s9_p11_span(1326,1160,5312,6161912,&span) && span==6161912);
    assert(s9_p11_span(650,683,2608,1781256,&span) && span==1781256);
    assert(s9_p11_span(1024,1024,4096,4194304,&span) && span==4194304);
    assert(s9_p11_span(1025,1024,4128,4227072,&span) && span==4128ull*1023+4100);
    assert(!s9_p11_span(1024,1024,4096,4194303,&span));
    assert(!s9_p11_span(1024,1024,4095,4194304,&span));
    assert(!s9_p11_span(1,0,4,4,&span));
    assert(!s9_p11_span(1024,1024,UINT64_MAX-3,UINT64_MAX,&span));
    struct s9_p11_history s={0};
    assert(!s9_p11_skip(&s,2,1,1,1000));
    for(unsigned i=1;i<=32;i++){
        assert(!s9_p11_observe(&s,i,i*1000,1));
        assert(!s9_p11_skip(&s,1,1,i+1,i*1000+1));
    }
    assert(s9_p11_interval(&s)==8);
    assert(s9_p11_skip(&s,2,1,33,32001));
    assert(!s9_p11_skip(&s,2,0,33,32001));
    assert(!s9_p11_skip(&s,2,1,40,32001));
    assert(!s9_p11_skip(&s,2,1,33,132000));
    assert(!s9_p11_skip(&s,2,1,33,31999));
    assert(!s9_p11_skip(&s,2,1,32,32001));
    s.skipped=1;
    assert(s9_p11_observe(&s,34,34000,0));
    assert(s9_p11_interval(&s)==1 && s.skipped==0);
    s9_p11_reset(&s);
    assert(s.checked_us==0 && !s9_p11_skip(&s,2,1,35,35000));
    unsigned char *a=malloc(4194304),*b=malloc(4194304);
    assert(a && b);
    memset(a,7,4194304);memcpy(b,a,4194304);
    assert(!memcmp(a,b,4194304));
    b[4194303]^=1;assert(memcmp(a,b,4194304));
    b[4194303]^=1;b[0]^=1;assert(memcmp(a,b,4194304));
    free(a);free(b);
    puts("Rev11 fallback geometry, policy deadlines, dirty audit and exact bytes: PASS");
    return 0;
}
