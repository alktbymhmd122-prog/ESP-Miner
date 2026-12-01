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

extern void *g_stratum_v2_driver;

#endif // STRATUM_V2_CLIENT_H_
