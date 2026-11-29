/* Preserve the HFS /private/var journal and device cache across hard resets.
 * Rev12 optional screen-OFF coalescing; no claim that a lack of UFS writes
 * proves the filesystem clean. Never skip an explicit filesystem fsync.
 * Default 5s, opt-in 15/30s increases possible reset-loss window. */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <time.h>
#include <mach/mach_time.h>
#include <sys/sysctl.h>
static int getint(const char *key,int def){
    int v=def;size_t n=sizeof(v);
    return sysctlbyname(key,&v,&n,NULL,0)==0 && n==sizeof(v)?v:def;
}
static uint64_t mono_ms(void){
    struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t)!=0)return 0;
    return (uint64_t)t.tv_sec*1000u+(uint64_t)t.tv_nsec/1000000u;
}
int main(int argc,char **argv){
    long every=argc>1?strtol(argv[1],NULL,10):5;
    unsigned long rounds=0,failed=0;
    if(every<1 || every>600)every=5;
    printf("var_sync: /private/var to the flash every %ld s\n",every);fflush(stdout);
    unsigned elapsed=0;int retired=0,last_policy=0;
    for(;;){
        /* Poll only at the original 5s cadence, and never wait longer
         * than the selected maximum. Unknown/read failure => stock. */
        sleep((unsigned)every);elapsed+=(unsigned)every;
        int requested=getint("kern.hakios.p12712_var_sync",0);
        int display=getint("kern.hakios.hi_display_requested",-1);
        int policy=!retired && every==5 && display==0 &&
            (requested==15 || requested==30)?requested:0;
        if(policy!=last_policy){printf("p12712-var-sync: requested=%d effective=%d on=%d retired=%d\n",requested,policy?policy:(int)every,display,retired);fflush(stdout);last_policy=policy;}
        if(policy && elapsed<(unsigned)policy)continue;
        uint64_t at=mono_ms(),tick0=mach_absolute_time();
        sync();
        int fd=open("/private/var",O_RDONLY);
        int ok=fd>=0 && fcntl(fd,F_FULLFSYNC)==0;
        if(fd>=0)close(fd);
        if(!ok){failed++;if(requested)retired=1;}
        uint64_t end=mono_ms(),tick1=mach_absolute_time();
        if(every==5 || requested || !ok){printf("p12712-var-flush: begin_ms=%llu end_ms=%llu interval=%u on=%d ok=%d retired=%d begin_ticks=%llu end_ticks=%llu\n",(unsigned long long)at,(unsigned long long)end,elapsed,display,ok,retired,(unsigned long long)tick0,(unsigned long long)tick1);fflush(stdout);}
        elapsed=0;
        if(++rounds%(unsigned long)(3600/every)==0){printf("var_sync: %lu flushes, %lu without F_FULLFSYNC\n",rounds,failed);fflush(stdout);}
    }
}
