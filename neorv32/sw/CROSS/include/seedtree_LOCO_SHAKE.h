#include <stdint.h>

#include "string.h"
#include "seedtree.h"

#include "csprng_hash_LOCO_SHAKE.h"

#define LEFT_CHILD(i) (2*(i)+1)
#define RIGHT_CHILD(i) (2*(i)+2)
#define PARENT(i) ( ((i)%2) ? (((i)-1)/2) : (((i)-2)/2) )
#define SIBLING(i) ( ((i)%2) ? (i)+1 : (i)-1 )

#define TO_PUBLISH 1
#define NOT_TO_PUBLISH 0

#if defined(NO_TREES)

int seed_leaves_LOCO_SHAKE(unsigned char rounds_seeds[T*SEED_LENGTH_BYTES],
                const unsigned char root_seed[SEED_LENGTH_BYTES],
                const unsigned char salt[SALT_LENGTH_BYTES]);

#else

void gen_seed_tree_LOCO_SHAKE(
    unsigned char seed_tree[NUM_NODES_SEED_TREE * SEED_LENGTH_BYTES],
    const unsigned char root_seed[SEED_LENGTH_BYTES],
    const unsigned char salt[SALT_LENGTH_BYTES]);

uint8_t rebuild_tree_LOCO_SHAKE(unsigned char
                      seed_tree[NUM_NODES_SEED_TREE*SEED_LENGTH_BYTES],
                      const unsigned char indices_to_publish[T],
                      const unsigned char *stored_seeds,
                      const unsigned char salt[SALT_LENGTH_BYTES]);

#endif
