#ifndef HAKIOS_P12781_ACTIVE_H
#define HAKIOS_P12781_ACTIVE_H
#include <stdint.h>
#include <stdbool.h>
/* Rev12 nonexclusive guard evidence (multiple reasons may coexist). */
static inline unsigned p12712_tail_reason(bool enabled,unsigned policy,unsigned load,unsigned sum,bool held,bool moving,bool late){
    return (!enabled?1u:0u)|(policy!=2?2u:0u)|(load>=70?4u:0u)|(sum>=150?8u:0u)|
        (held?16u:0u)|(moving?32u:0u)|(late?64u:0u);
}
/* Only the Scion policy-2 touch tail, not demand/finger/animation floors.
 * Stock cap is always an upper bound; no extra ACPM or scheduler writes. */
static inline uint32_t p12781_tail_target(uint32_t stock,bool big,bool enabled,unsigned policy,
    unsigned load,unsigned sum,bool held,bool moving,bool late){
    if(p12712_tail_reason(enabled,policy,load,sum,held,moving,late))return stock;
    uint32_t cap=big?1261000u:1053000u;
    return stock<cap?stock:cap;
}
#endif
