#pragma once

#include <stdint.h>
#include <stdalign.h>
#include <stdio.h>
#include <assert.h>

#include "CROSS.h"
#include "CROSS_LOCO_SHAKE.h"
#include "csprng_hash_LOCO_SHAKE.h"

#include "fp_arith.h"
#include "pack_unpack.h"
#include "string.h"
#include "neorv32_randombytes.h"

#include "merkle_tree.h"
#include "merkle_tree_LOCO_SHAKE.h"

#include "seedtree.h"
#include "seedtree_LOCO_SHAKE.h"

/* keygen cannot fail */
void CROSS_keygen_LOCO_SHAKE(sk_t *SK,  pk_t *PK);

/* sign cannot fail */
void CROSS_sign_LOCO_SHAKE(
    const sk_t * const SK,
    const char * const m,
    const uint64_t mlen,
    CROSS_sig_t * const sig);

/* verify returns 1 if signature is ok, 0 otherwise */
int CROSS_verify_LOCO_SHAKE(
    const pk_t * const PK,
    const char * const m,
    const uint64_t mlen,
    const CROSS_sig_t * const sig);
