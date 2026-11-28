/* Rev11 exact copied-texture comparison and bounded opt-in sampling.
 * No VM provenance or producer immutability is inferred from unchanged bytes. */
#ifndef S9_P12711_FALLBACK_H
#define S9_P12711_FALLBACK_H
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#define S9_P11_MIN_BYTES (1024u*1024u)
#define S9_P11_MAX_BYTES (12u*1024u*1024u)
#define S9_P11_BUDGET (32u*1024u*1024u)
#define S9_P11_DEADLINE_US 100000u
struct s9_p11_history {
    uint64_t checked_us;
    uint32_t checked_frame, clean, skipped;
};
static inline int s9_p11_span(uint32_t w,uint32_t h,uint64_t stride,uint64_t alloc,uint64_t *out){
    uint64_t line=(uint64_t)w*4u;
    if(!w || !h || stride<line || (stride&3u) || stride>(UINT64_MAX-line)/(h>1?h-1:1))return 0;
    uint64_t n=stride*(h-1u)+line;
    if(n>alloc || n<S9_P11_MIN_BYTES || n>S9_P11_MAX_BYTES)return 0;
    *out=n;return 1;
}
static inline void s9_p11_reset(struct s9_p11_history *s){memset(s,0,sizeof(*s));}
static inline unsigned s9_p11_interval(const struct s9_p11_history *s){
    return s->clean>=32?8u:s->clean>=16?4u:s->clean>=8?2u:1u;
}
/* Only explicit mode 2 permits accelerated sampling, and only for an
 * exact uploaded snapshot with a stable observed seed. No claim of
 * immutability; a skipped check is NEVER counted as unchanged. */
static inline int s9_p11_skip(const struct s9_p11_history *s,unsigned mode,
        int eligible,uint32_t frame,uint64_t now){
    if(mode!=2 || !eligible || !s->checked_us || now<s->checked_us ||
       now-s->checked_us>=S9_P11_DEADLINE_US || frame<=s->checked_frame)return 0;
    return frame-s->checked_frame<s9_p11_interval(s);
}
static inline int s9_p11_observe(struct s9_p11_history *s,uint32_t frame,uint64_t now,int same){
    int missed=!same && s->skipped!=0;
    s->checked_frame=frame;s->checked_us=now;s->skipped=0;
    if(same){if(s->clean<32)s->clean++;}else s->clean=0;
    return missed;
}
#endif
