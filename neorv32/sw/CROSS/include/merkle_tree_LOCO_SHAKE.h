
#if defined(NO_TREES)

void tree_root_LOCO_SHAKE(
    uint8_t root[HASH_DIGEST_LENGTH],
    uint8_t leaves[T][HASH_DIGEST_LENGTH]
);

uint8_t recompute_root_LOCO_SHAKE(
    uint8_t root[HASH_DIGEST_LENGTH],
    uint8_t recomputed_leaves[T][HASH_DIGEST_LENGTH],
    const uint8_t mtp[W*HASH_DIGEST_LENGTH],
    const uint8_t leaves_to_reveal[T]
);

#else

/* Stub of the interface to Merkle tree root computer from all leaves */
void tree_root_LOCO_SHAKE(
    uint8_t root[HASH_DIGEST_LENGTH],
    uint8_t tree[NUM_NODES_MERKLE_TREE * HASH_DIGEST_LENGTH],
    uint8_t leaves[T][HASH_DIGEST_LENGTH]
);

/* stub of the interface to Merkle tree recomputation given the proof and
 * the computed leaves */
uint8_t recompute_root_LOCO_SHAKE(
    uint8_t root[HASH_DIGEST_LENGTH],
    uint8_t recomputed_leaves[T][HASH_DIGEST_LENGTH],
    const uint8_t mtp[HASH_DIGEST_LENGTH*TREE_NODES_TO_STORE],
    const uint8_t leaves_to_reveal[T]
);
#endif
