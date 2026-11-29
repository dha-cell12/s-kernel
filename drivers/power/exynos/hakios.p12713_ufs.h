/* Rev13 optional UFS floor suspend. Include after idle state and set_rate.
 * The governor is the only writer of frequency and normal ACK generations.
 * UFS callers reserve before driver mutexes; no ACPM on the storage thread.
 * Timeout retires the optional optimization and takes the existing lease
 * abort/ordinary I/O path. It is NOT an affirmative stock-floor witness. */
#ifndef HAKIOS_P12713_UFS_H
#define HAKIOS_P12713_UFS_H
extern int get_preemption_level(void);
extern unsigned hakios_p12712_ufs_state(void);
extern bool hakios_p12713_ufs_untracked(void);
static bool p13_ufs_scope(uint64_t lease){
    return __atomic_load_n(&p13_ufs_hold_ms,__ATOMIC_ACQUIRE) &&
        !__atomic_load_n(&p13_ufs_retired,__ATOMIC_ACQUIRE) &&
        (lease&P127_MASK)==P127545_COMPOSITE &&
        __atomic_load_n(&p1277_auto_enabled,__ATOMIC_ACQUIRE) &&
        lease==__atomic_load_n(&p1277_auto_lease,__ATOMIC_ACQUIRE) &&
        lease==__atomic_load_n(&hakios_p127_lease,__ATOMIC_ACQUIRE) &&
        __atomic_load_n(&p1277_auto_state,__ATOMIC_ACQUIRE)==P77_ACTIVE &&
        __atomic_load_n(&p1277_auto_stage,__ATOMIC_ACQUIRE)>=5 &&
        !__atomic_load_n(&p1277_l2_state,__ATOMIC_ACQUIRE) &&
        !__atomic_load_n(&p1277_l2_request,__ATOMIC_ACQUIRE) &&
        !hakios_p9_panel_auto_on();
}
static bool p13_ufs_can_bypass(uint64_t lease,uint64_t now){
    uint64_t s=__atomic_load_n(&p13_ufs_gate,__ATOMIC_ACQUIRE);
    uint64_t began=__atomic_load_n(&p13_ufs_began,__ATOMIC_ACQUIRE);
    unsigned io=hakios_p12712_ufs_state();
    return p13_ufs_scope(lease) && (s&P13_UFS_READY) && p13_ufs_count(s) &&
        !hakios_p12713_ufs_untracked() && (io&8u) && (io&3u) && !(io&~11u) &&
        began && now>=began && now-began<p1274_ticks_ms(2000);
}
static bool p13_ufs_suspend_expired(uint64_t now){
    uint64_t began=__atomic_load_n(&p13_ufs_began,__ATOMIC_ACQUIRE);
    return p13_ufs_block_floor() && began && now>=began && now-began>=p1274_ticks_ms(2000);
}
static void p13_ufs_revoke(void){
    __atomic_store_n(&p13_ufs_retired,1,__ATOMIC_RELEASE);
    /* Invalidate the witness even if references remain. Their count is
     * retained so no new LITTLE trial can start until all callers drain. */
    __atomic_fetch_and(&p13_ufs_gate,~P13_UFS_READY,__ATOMIC_ACQ_REL);
    uint64_t lease=__atomic_load_n(&p1277_auto_lease,__ATOMIC_ACQUIRE);
    if((lease&P127_MASK)==P127545_COMPOSITE)(void)hakios_p12710_stop_owned(lease,8,1);
    (void)thread_wakeup_prim((event_t)&p13_ufs_gate,FALSE,THREAD_AWAKENED);
}
static void p13_ufs_service(uint64_t now){
    uint64_t s=__atomic_load_n(&p13_ufs_gate,__ATOMIC_ACQUIRE);
    unsigned hold=__atomic_load_n(&p13_ufs_hold_ms,__ATOMIC_ACQUIRE);
    if(!p13_ufs_count(s)){
        if(!(s&P13_UFS_READY))return;
        uint64_t done=__atomic_load_n(&p13_ufs_done_at,__ATOMIC_ACQUIRE);
        if(hold && !__atomic_load_n(&p13_ufs_retired,__ATOMIC_ACQUIRE) &&
           (!done || now<done || now-done<p1274_ticks_ms(hold)))return;
        uint64_t next=p13_ufs_next(s);
        if(__atomic_compare_exchange_n(&p13_ufs_gate,&s,next,false,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)){
            __atomic_store_n(&p13_ufs_began,0,__ATOMIC_RELEASE);
            __atomic_fetch_add(&p13_ufs_resumes,1,__ATOMIC_RELAXED);
        }
        return;
    }
    if((s&P13_UFS_READY) || !hold || __atomic_load_n(&p13_ufs_retired,__ATOMIC_ACQUIRE))return;
    uint64_t lease=__atomic_load_n(&p1277_auto_lease,__ATOMIC_ACQUIRE);
    if((lease&P127_MASK)!=P127545_COMPOSITE)return;
    if(!hakios_p124_ufs_safe() || gov_policy!=2 || clusters[0].online!=4 ||
       clusters[0].floor!=1053000u || ceiling_now(&clusters[0])<1053000u){p13_ufs_revoke();return;}
    if(clusters[0].cur<1053000u){
        __atomic_fetch_add(&p13_ufs_raises,1,__ATOMIC_RELAXED);
        set_rate(&clusters[0],1053000u,ceiling_now(&clusters[0]));
    }
    uint8_t v=0;
    if(!p1277_auto_rate(0,true) || hakios_acpm_pmic_read(HAKIOS_ACPM_PMIC_PMIC,0x23,&v) ||
       300000u+6250u*v<762500u){p13_ufs_revoke();return;}
    /* References prevent normal downshifts until completion. Publish the
     * start before the ready bit; a new caller must observe the same epoch. */
    uint64_t gen=p13_ufs_gen(s);
    __atomic_store_n(&p13_ufs_began,mach_absolute_time(),__ATOMIC_RELEASE);
    do{
        if(!p13_ufs_count(s) || p13_ufs_gen(s)!=gen ||
           __atomic_load_n(&p13_ufs_retired,__ATOMIC_ACQUIRE))return;
    }while(!__atomic_compare_exchange_n(&p13_ufs_gate,&s,s|P13_UFS_READY,false,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE));
    if(__atomic_load_n(&p13_ufs_retired,__ATOMIC_ACQUIRE)){
        __atomic_fetch_and(&p13_ufs_gate,~P13_UFS_READY,__ATOMIC_ACQ_REL);return;
    }
    __atomic_fetch_add(&p13_ufs_episodes,1,__ATOMIC_RELAXED);
    (void)thread_wakeup_prim((event_t)&p13_ufs_gate,FALSE,THREAD_AWAKENED);
}
bool hakios_p12713_ufs_enter(void);
void hakios_p12713_ufs_leave(void);
bool hakios_p12713_ufs_enter(void){
    if(!__atomic_load_n(&p13_ufs_hold_ms,__ATOMIC_ACQUIRE) ||
       __atomic_load_n(&p13_ufs_retired,__ATOMIC_ACQUIRE) ||
       !__atomic_load_n(&p1277_auto_enabled,__ATOMIC_ACQUIRE))return false;
    uint64_t s=__atomic_load_n(&p13_ufs_gate,__ATOMIC_ACQUIRE);
    do{
        if(p13_ufs_count(s)==P13_UFS_COUNT_MASK){p13_ufs_revoke();return false;}
    }while(!__atomic_compare_exchange_n(&p13_ufs_gate,&s,s+1,false,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE));
    __atomic_fetch_add(&p13_ufs_requests,1,__ATOMIC_RELAXED);
    uint64_t gen=p13_ufs_gen(s);
    uint64_t lease=__atomic_load_n(&p1277_auto_lease,__ATOMIC_ACQUIRE);
    /* No new low-floor lease can be admitted while a ref exists. Only
     * an already active eligible owner needs a synchronous handshake. */
    if(p13_ufs_ack(s,gen) || (lease&P127_MASK)!=P127545_COMPOSITE)return true;
    uint64_t began=mach_absolute_time(),until=began+p1274_ticks_ms(100);
    __atomic_fetch_add(&p13_ufs_waits,1,__ATOMIC_RELAXED);
    if(!ml_get_interrupts_enabled() || ml_at_interrupt_context() || get_preemption_level()!=0){
        p13_ufs_revoke();return true;
    }
    for(;;){
        uint64_t live=__atomic_load_n(&p13_ufs_gate,__ATOMIC_ACQUIRE);
        if(p13_ufs_ack(live,gen) || !__atomic_load_n(&p1277_auto_lease,__ATOMIC_ACQUIRE) ||
           __atomic_load_n(&p13_ufs_retired,__ATOMIC_ACQUIRE))break;
        if(mach_absolute_time()>=until){
            __atomic_fetch_add(&p13_ufs_timeout,1,__ATOMIC_RELAXED);
            p13_ufs_revoke();break;
        }
        (void)assert_wait_deadline((event_t)&p13_ufs_gate,THREAD_UNINT,until);
        /* Recheck after asserting the wait, avoiding a lost ACK. */
        live=__atomic_load_n(&p13_ufs_gate,__ATOMIC_ACQUIRE);
        if(p13_ufs_ack(live,gen) || !__atomic_load_n(&p1277_auto_lease,__ATOMIC_ACQUIRE) ||
           __atomic_load_n(&p13_ufs_retired,__ATOMIC_ACQUIRE))
            (void)thread_wakeup_prim((event_t)&p13_ufs_gate,FALSE,THREAD_AWAKENED);
        else (void)thread_wakeup_prim((event_t)&boost_event,FALSE,THREAD_AWAKENED);
        (void)thread_block(NULL);
    }
    uint64_t took=mach_absolute_time()-began,old=__atomic_load_n(&p13_ufs_wait_max,__ATOMIC_RELAXED);
    __atomic_fetch_add(&p13_ufs_wait_ticks,took,__ATOMIC_RELAXED);
    while(old<took && !__atomic_compare_exchange_n(&p13_ufs_wait_max,&old,took,false,__ATOMIC_RELAXED,__ATOMIC_RELAXED)){}
    return true;
}
void hakios_p12713_ufs_leave(void){
    uint64_t now=mach_absolute_time(),old=__atomic_load_n(&p13_ufs_done_at,__ATOMIC_RELAXED);
    while(old<now && !__atomic_compare_exchange_n(&p13_ufs_done_at,&old,now,false,__ATOMIC_RELEASE,__ATOMIC_RELAXED)){}
    __atomic_fetch_sub(&p13_ufs_gate,1,__ATOMIC_ACQ_REL);
}
static int p12713_ufs_hold_sysctl(__unused struct sysctl_oid *o,__unused void *a,__unused int b,struct sysctl_req *req){
    int v=(int)__atomic_load_n(&p13_ufs_hold_ms,__ATOMIC_ACQUIRE);
    int e=sysctl_io_number(req,v,sizeof(v),&v,NULL);if(e || !req->newptr)return e;
    if(v!=0 && v!=200 && v!=500)return EINVAL;
    /* Rev14: timeout does not prove stock restore. Refuse unsafe admission. */
    if(v)return ENOTSUP;
    if(v && (!p1279_profile || !gov_running || gov_policy!=2 ||
       !hakios_p124_ufs_safe() || !__atomic_load_n(&p1277_auto_enabled,__ATOMIC_ACQUIRE) ||
       __atomic_load_n(&p1277_auto_stage,__ATOMIC_ACQUIRE)<5 ||
       __atomic_load_n(&p13_ufs_retired,__ATOMIC_ACQUIRE)))return EPERM;
    __atomic_store_n(&p13_ufs_hold_ms,(uint32_t)v,__ATOMIC_RELEASE);
    return 0;
}
SYSCTL_PROC(_kern_hakios,OID_AUTO,p12713_ufs_hold,CTLTYPE_INT|CTLFLAG_RW|CTLFLAG_LOCKED|CTLFLAG_KERN,NULL,0,p12713_ufs_hold_sysctl,"I","Rev14 UFS floor handshake unavailable pending verified safe rollback; only 0");
static int p12713_ufs_stats(__unused struct sysctl_oid *o,__unused void *a,__unused int b,struct sysctl_req *req){
    char out[400];uint64_t s=__atomic_load_n(&p13_ufs_gate,__ATOMIC_ACQUIRE),ns=0,mx=0;
    absolutetime_to_nanoseconds(__atomic_load_n(&p13_ufs_wait_ticks,__ATOMIC_RELAXED),&ns);
    absolutetime_to_nanoseconds(__atomic_load_n(&p13_ufs_wait_max,__ATOMIC_RELAXED),&mx);
    snprintf(out,sizeof(out),"version=1 hold=%u retired=%u refs=%u ready=%u gen=%u requests=%llu episodes=%llu resumes=%llu raises=%llu waits=%llu wait_us=%llu max_us=%llu timeout=%llu",
        __atomic_load_n(&p13_ufs_hold_ms,__ATOMIC_ACQUIRE),__atomic_load_n(&p13_ufs_retired,__ATOMIC_ACQUIRE),p13_ufs_count(s),(s&P13_UFS_READY)?1u:0u,(unsigned)(s>>32),
        (unsigned long long)__atomic_load_n(&p13_ufs_requests,__ATOMIC_RELAXED),(unsigned long long)__atomic_load_n(&p13_ufs_episodes,__ATOMIC_RELAXED),
        (unsigned long long)__atomic_load_n(&p13_ufs_resumes,__ATOMIC_RELAXED),(unsigned long long)__atomic_load_n(&p13_ufs_raises,__ATOMIC_RELAXED),
        (unsigned long long)__atomic_load_n(&p13_ufs_waits,__ATOMIC_RELAXED),(unsigned long long)(ns/1000),(unsigned long long)(mx/1000),
        (unsigned long long)__atomic_load_n(&p13_ufs_timeout,__ATOMIC_RELAXED));
    return SYSCTL_OUT(req,out,strlen(out)+1);
}
SYSCTL_PROC(_kern_hakios,OID_AUTO,p12713_ufs_stats,CTLTYPE_STRING|CTLFLAG_RD|CTLFLAG_LOCKED|CTLFLAG_KERN,NULL,0,p12713_ufs_stats,"A","Rev13 generation and floor handshake witness");
#endif
