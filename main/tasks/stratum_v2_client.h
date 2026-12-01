#include "stratum_driver.h"
#ifndef STRATUM_V2_CLIENT_H_
#define STRATUM_V2_CLIENT_H_

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    STRATUM_PROTO_AUTO = 0,
    STRATUM_PROTO_V1   = 1,
    STRATUM_PROTO_V2   = 2
} stratum_proto_mode_t;

typedef struct {
    const char *host;
    uint16_t port;
    const char *user;
    const char *pass;
    const char *sv2_authority_key;
    stratum_proto_mode_t proto_mode;
} pool_target_t;

typedef struct __attribute__((aligned(4))) {
    uint32_t version;
    uint32_t nbits;
    uint32_t ntime;
    uint8_t  prev_block_hash[32];
    uint8_t  merkle_root[32];
    uint8_t  job_id[32];
    bool     clean_jobs;
    uint8_t  pad[3];
} aligned_mining_job_t;

extern const stratum_driver_t g_stratum_v2_driver;

#endif // STRATUM_V2_CLIENT_H_

typedef enum {
    STRATUM_MODE_AUTO = 0,
    STRATUM_MODE_V1_ONLY = 1,
    STRATUM_MODE_V2_PREFERRED = 2
} stratum_dual_mode_t;

static inline stratum_dual_mode_t resolve_stratum_mode(stratum_proto_mode_t proto, bool v2_supported)
{
    if (proto == STRATUM_PROTO_V2 && v2_supported) {
        return STRATUM_MODE_V2_PREFERRED;
    }
    if (proto == STRATUM_PROTO_V1) {
        return STRATUM_MODE_V1_ONLY;
    }
    return STRATUM_MODE_AUTO;
}
