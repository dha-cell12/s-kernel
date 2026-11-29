/* Execute the real Rev13 governor handshake against deterministic fake
 * clock, sleep, frequency and UFS witnesses. No hardware operations. */
#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#define __unused __attribute__((unused))
#define SYSCTL_PROC(...)
#define SYSCTL_OUT(...) 0
#define FALSE 0
#define THREAD_AWAKENED 0
#define THREAD_UNINT 0
#define P127_MASK 1023ull
#define P127545_COMPOSITE 69u
#define P77_ACTIVE 4
#define HAKIOS_ACPM_PMIC_PMIC 0
typedef void *event_t;
struct sysctl_oid{int x;};
struct sysctl_req{void *newptr;};
static int sysctl_io_number(struct sysctl_req*r,int a,size_t n,int*b,void*c){(void)r;(void)a;(void)n;(void)b;(void)c;return 0;}
#include "../../drivers/power/exynos/hakios.p12713_floor.h"
static uint32_t p13_ufs_hold_ms,p13_ufs_retired;
static uint64_t p13_ufs_gate,p13_ufs_done_at,p13_ufs_began,p13_ufs_waits,p13_ufs_wait_ticks,p13_ufs_wait_max,p13_ufs_timeout;
static uint64_t p13_ufs_episodes,p13_ufs_resumes,p13_ufs_requests,p13_ufs_raises;
static uint32_t p1277_auto_enabled=1,p1277_auto_state=P77_ACTIVE,p1277_auto_stage=5,p1277_l2_state,p1277_l2_request,gov_policy=2;
static uint64_t p1277_auto_lease,hakios_p127_lease;
static bool p1279_profile=true,gov_running=true,unsafe,untracked,panel,stall,irq_context,bad_rail;
static unsigned io_state=10,cap=1053000,boost_event;
static uint64_t tick=1000000;
struct cluster{unsigned online,floor,cur;} clusters[2]={{4,1053000,598000},{4,650000,650000}};
static uint64_t mach_absolute_time(void){return tick;}
static uint64_t p1274_ticks_ms(unsigned ms){return (uint64_t)ms*1000u;}
static void absolutetime_to_nanoseconds(uint64_t t,uint64_t*n){*n=t*1000u;}
static bool hakios_p9_panel_auto_on(void){return panel;}
static bool hakios_p124_ufs_safe(void){return !unsafe;}
static unsigned hakios_p12712_ufs_state(void){return io_state;}
static bool hakios_p12713_ufs_untracked(void){return untracked;}
static bool p13_ufs_block_floor(void){return p13_ufs_count(p13_ufs_gate) || (p13_ufs_gate&P13_UFS_READY);}
static bool hakios_p12710_stop_owned(uint64_t l,unsigned r,unsigned s){(void)r;(void)s;if(l==hakios_p127_lease){hakios_p127_lease=0;return true;}return false;}
static int thread_wakeup_prim(event_t e,int a,int b){(void)e;(void)a;(void)b;return 0;}
static int assert_wait_deadline(event_t e,int a,uint64_t d){(void)e;(void)a;(void)d;return 0;}
static unsigned ceiling_now(struct cluster*c){(void)c;return cap;}
static void set_rate(struct cluster*c,unsigned khz,unsigned max){assert(khz<=max);c->cur=khz;}
static bool p1277_auto_rate(unsigned r,bool stock){(void)r;return stock && clusters[0].cur>=1053000;}
static int hakios_acpm_pmic_read(int p,int a,uint8_t*v){(void)p;(void)a;*v=bad_rail?54:74;return 0;}
static bool ml_get_interrupts_enabled(void){return !irq_context;}
static bool ml_at_interrupt_context(void){return irq_context;}
static int get_preemption_level(void){return irq_context?1:0;}
static int thread_block(void *p);
#include "../../drivers/power/exynos/hakios.p12713_ufs.h"
static int thread_block(void *p){(void)p;tick+=1000;if(!stall)p13_ufs_service(tick);return 0;}
static void reset(void){
    p13_ufs_hold_ms=200;p13_ufs_retired=0;p13_ufs_gate=p13_ufs_done_at=p13_ufs_began=0;
    p13_ufs_waits=p13_ufs_wait_ticks=p13_ufs_wait_max=p13_ufs_timeout=p13_ufs_episodes=p13_ufs_resumes=p13_ufs_requests=p13_ufs_raises=0;
    p1277_auto_lease=hakios_p127_lease=(((tick+120000000)&~P127_MASK)|69);
    p1277_auto_enabled=1;p1277_auto_state=P77_ACTIVE;p1277_auto_stage=5;p1277_l2_state=p1277_l2_request=0;
    clusters[0].cur=598000;unsafe=untracked=panel=stall=irq_context=bad_rail=false;cap=1053000;io_state=10;
}
int main(void){
    reset();uint64_t lease=hakios_p127_lease;
    assert(hakios_p12713_ufs_enter());assert(p13_ufs_gate&P13_UFS_READY);assert(clusters[0].cur==1053000 && p13_ufs_raises==1);
    assert(p13_ufs_can_bypass(lease,tick));assert(hakios_p12713_ufs_enter());assert(p13_ufs_count(p13_ufs_gate)==2 && p13_ufs_waits==1);
    hakios_p12713_ufs_leave();tick+=500000;p13_ufs_service(tick);assert(p13_ufs_count(p13_ufs_gate)==1 && (p13_ufs_gate&P13_UFS_READY));
    hakios_p12713_ufs_leave();uint64_t gen=p13_ufs_gen(p13_ufs_gate);tick+=199000;p13_ufs_service(tick);assert(p13_ufs_block_floor());
    assert(hakios_p12713_ufs_enter());assert(p13_ufs_waits==1);hakios_p12713_ufs_leave();tick+=200000;p13_ufs_service(tick);
    assert(!p13_ufs_block_floor() && p13_ufs_gen(p13_ufs_gate)!=gen && p13_ufs_resumes==1 && !p13_ufs_ack(p13_ufs_gate,gen));
    clusters[0].cur=598000;assert(hakios_p12713_ufs_enter());assert(p13_ufs_episodes==2 && p13_ufs_raises==2);
    untracked=true;assert(!p13_ufs_can_bypass(lease,tick));untracked=false;p1277_l2_state=1;assert(!p13_ufs_can_bypass(lease,tick));p1277_l2_state=0;
    tick+=2000000;assert(p13_ufs_suspend_expired(tick) && !p13_ufs_can_bypass(lease,tick));hakios_p12713_ufs_leave();
    reset();stall=true;assert(hakios_p12713_ufs_enter());assert(p13_ufs_timeout==1 && p13_ufs_retired && !hakios_p127_lease && !(p13_ufs_gate&P13_UFS_READY));hakios_p12713_ufs_leave();
    reset();bad_rail=true;assert(hakios_p12713_ufs_enter());assert(p13_ufs_retired && !hakios_p127_lease && !(p13_ufs_gate&P13_UFS_READY));hakios_p12713_ufs_leave();
    reset();cap=832000;assert(hakios_p12713_ufs_enter());assert(p13_ufs_retired && !hakios_p127_lease && clusters[0].cur==598000);hakios_p12713_ufs_leave();
    reset();irq_context=true;assert(hakios_p12713_ufs_enter());assert(p13_ufs_retired && !hakios_p127_lease && p13_ufs_raises==0);hakios_p12713_ufs_leave();
    puts("Rev13 actual UFS handshake: shared ACK, holdoff, epoch, scope, timeout, rail/thermal/IRQ refusal PASS (mock)");
}
