/* Rev13: pure packed admission state. Generation is invalidated by the
 * governor only with zero references. A ready generation cannot be revoked
 * by a normal downshift while a submitter owns a reference. */
#ifndef HAKIOS_P12713_FLOOR_H
#define HAKIOS_P12713_FLOOR_H
#include <stdint.h>
#define P13_UFS_COUNT_MASK 0x7fffffffull
#define P13_UFS_READY      0x80000000ull
#define P13_UFS_GEN_MASK   0xffffffff00000000ull
static inline uint32_t p13_ufs_count(uint64_t s){return (uint32_t)(s&P13_UFS_COUNT_MASK);}
static inline uint64_t p13_ufs_gen(uint64_t s){return s&P13_UFS_GEN_MASK;}
static inline int p13_ufs_ack(uint64_t s,uint64_t gen){return (s&P13_UFS_READY) && p13_ufs_gen(s)==gen;}
static inline uint64_t p13_ufs_next(uint64_t s){return (p13_ufs_gen(s)+(1ull<<32))&P13_UFS_GEN_MASK;}
#endif
