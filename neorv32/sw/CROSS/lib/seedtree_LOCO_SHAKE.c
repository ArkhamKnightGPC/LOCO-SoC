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

int seed_leaves_LOCO_SHAKE(
    unsigned char rounds_seeds[T*SEED_LENGTH_BYTES],
    const unsigned char root_seed[SEED_LENGTH_BYTES],
    const unsigned char salt[SALT_LENGTH_BYTES]
){
    const uint32_t csprng_input_len = SALT_LENGTH_BYTES + SEED_LENGTH_BYTES;
    unsigned char csprng_input[csprng_input_len];
    memcpy(csprng_input, root_seed, SEED_LENGTH_BYTES);
    memcpy(csprng_input + SEED_LENGTH_BYTES, salt, SALT_LENGTH_BYTES);

    unsigned char quad_seed[4*SEED_LENGTH_BYTES];

    totalSqueezeByteLen = 4*SEED_LENGTH_BYTES;
    csprng_initialize_LOCO_SHAKE(
        csprng_input,
        csprng_input_len,
        totalSqueezeByteLen,
        CSPRNG_DOMAIN_SEP_CONST
    );
    csprng_randombytes_LOCO_SHAKE(quad_seed, 4*SEED_LENGTH_BYTES);


   int remainders[4] = {0};
   if(T%4 > 0){ remainders[0] = 1; }
   if(T%4 > 1){ remainders[1] = 1; }
   if(T%4 > 2){ remainders[2] = 1; }

   int offset = 0;
   uint16_t dsc_counter = 0;
   for (int i = 0; i < 4; i++){
        memcpy(csprng_input,&quad_seed[i*SEED_LENGTH_BYTES],SEED_LENGTH_BYTES);
        dsc_counter += 1;

        totalSqueezeByteLen = (T/4+remainders[i])*SEED_LENGTH_BYTES;
        csprng_initialize_LOCO_SHAKE(
            csprng_input,
            csprng_input_len,
            totalSqueezeByteLen,
            CSPRNG_DOMAIN_SEP_CONST + dsc_counter
        );
        csprng_randombytes_LOCO_SHAKE(
            &rounds_seeds[((T/4)*i+offset)*SEED_LENGTH_BYTES],
            (T/4+remainders[i])*SEED_LENGTH_BYTES
        );

        offset += remainders[i];
   }
   return T;
}

#else

/**
 * unsigned char *seed_tree:
 * it is intended as an output parameter;
 * storing the linearized seed tree
 *
 * The root seed is taken as a parameter.
 * The seed of its TWO children are computed expanding (i.e., shake128...) the
 * entropy in "salt" + "seedBytes of the parent" +
 *            "int, encoded over 16 bits - uint16_t,  associated to each node
 *             from roots to leaves layer-by-layer from left to right,
 *             counting from 0 (the integer bound with the root node)"
 */
void gen_seed_tree_LOCO_SHAKE(
    unsigned char seed_tree[NUM_NODES_SEED_TREE * SEED_LENGTH_BYTES],
    const unsigned char root_seed[SEED_LENGTH_BYTES],
    const unsigned char salt[SALT_LENGTH_BYTES]
){
    /* input buffer to the CSPRNG, contains the seed to be expanded, a salt,
     * and the integer index of the node being expanded for domain separation */
    const uint32_t csprng_input_len = SALT_LENGTH_BYTES +
        SEED_LENGTH_BYTES;
    unsigned char csprng_input[csprng_input_len];

    memcpy(csprng_input+SEED_LENGTH_BYTES, salt, SALT_LENGTH_BYTES);

    /* Set the root seed in the tree from the received parameter */
    memcpy(seed_tree,root_seed,SEED_LENGTH_BYTES);

    /* off contains the offsets required to move between two layers in order
     * to compensate for the truncation.
     * npl contains the number of nodes per level.
     * lpl contains the number of leaves per level
     * */
    const uint16_t off[LOG2(T)+1] = TREE_OFFSETS;
    const uint16_t npl[LOG2(T)+1] = TREE_NODES_PER_LEVEL;
    const uint16_t lpl[LOG2(T)+1] = TREE_LEAVES_PER_LEVEL;

    /* Generate the log_2(t) layers from the root, each iteration generates a tree
     * level; iterate on nodes of the parent level; the leaf nodes on each level
     * don't need to be expanded, thus only iterate to npl[level]-lpl[level] */
    int start_node = 0;
    for (int level = 0; level < LOG2(T); level++){
        for (int node_in_level = 0; node_in_level < npl[level]-lpl[level]; node_in_level++ ) {
            uint16_t father_node = start_node + node_in_level;
            uint16_t left_child_node = LEFT_CHILD(father_node) - off[level];

            /* prepare the CSPRNG input to expand the father node */
            memcpy(csprng_input,
                    seed_tree + father_node*SEED_LENGTH_BYTES,
                    SEED_LENGTH_BYTES);

            /* Domain separation using father node index */
            uint16_t domain_sep = CSPRNG_DOMAIN_SEP_CONST + father_node;

            /* Generate the children (stored contiguously).
             * By construction, the tree has always two children */
            totalSqueezeByteLen = 2*SEED_LENGTH_BYTES;
            csprng_initialize_LOCO_SHAKE(
                csprng_input,
                csprng_input_len,
                totalSqueezeByteLen,
                domain_sep);
            csprng_randombytes_LOCO_SHAKE(
                seed_tree + left_child_node*SEED_LENGTH_BYTES,
                2*SEED_LENGTH_BYTES
            );
        }
        start_node += npl[level];
    }
} /* end generate_seed_tree */

/*****************************************************************************/

uint8_t rebuild_tree_LOCO_SHAKE(unsigned char
                      seed_tree[NUM_NODES_SEED_TREE*SEED_LENGTH_BYTES],
                      const unsigned char indices_to_publish[T],
                      const unsigned char *stored_seeds,
                      const unsigned char salt[SALT_LENGTH_BYTES])
{
    /* complete linearized binary tree containing boolean values determining
     * if a node is to be released or not according to aboves convention
     */
    unsigned char flags_tree_to_publish[NUM_NODES_SEED_TREE] = {0};
    compute_seeds_to_publish(flags_tree_to_publish, indices_to_publish);

    const uint32_t csprng_input_len = SALT_LENGTH_BYTES +
        SEED_LENGTH_BYTES;
    unsigned char csprng_input[csprng_input_len];

    const uint16_t off[LOG2(T)+1] = TREE_OFFSETS;
    const uint16_t npl[LOG2(T)+1] = TREE_NODES_PER_LEVEL;
    const uint16_t lpl[LOG2(T)+1] = TREE_LEAVES_PER_LEVEL;

    memcpy(csprng_input + SEED_LENGTH_BYTES, salt, SALT_LENGTH_BYTES);

    /* regenerating the seed tree never starts from the root, as it is never
     * disclosed */
    int nodes_used = 0;
    int start_node = 1;
    for (int level = 1; level <= LOG2(T); level++){
        for (int node_in_level = 0; node_in_level < npl[level]; node_in_level++ ) {
            uint16_t current_node = start_node + node_in_level;
            uint16_t father_node = PARENT(current_node) + (off[level-1] >> 1);
            uint16_t left_child = LEFT_CHILD(current_node) - off[level];

            /* if the current node is a seed which was published (thus its father
             * was not), memcpy it in place */
            if ( flags_tree_to_publish[current_node] == TO_PUBLISH ) {
                if ( flags_tree_to_publish[father_node] == NOT_TO_PUBLISH ) {
                    memcpy(seed_tree + current_node*SEED_LENGTH_BYTES,
                            stored_seeds + nodes_used*SEED_LENGTH_BYTES,
                            SEED_LENGTH_BYTES );
                    nodes_used++;
                }
            }
            /* If the current node is published and not a leaf, CSPRNG-expand its children.
             * Since there is no reason of expanding leaves, only iterate to nodes per level (npl)
             * minus leaves per level (lpl) in each level */
            if ( ( flags_tree_to_publish[current_node] == TO_PUBLISH ) && (node_in_level < npl[level]-lpl[level] ) ) {
                /* prepare the CSPRNG input to expand the children of node current_node */
                memcpy(csprng_input,
                        seed_tree + current_node*SEED_LENGTH_BYTES,
                        SEED_LENGTH_BYTES);

                /* Domain separation using father node index */
                uint16_t domain_sep = CSPRNG_DOMAIN_SEP_CONST + current_node;

                /* expand the children (stored contiguously), by construction always two children */
                totalSqueezeByteLen = 2*SEED_LENGTH_BYTES;
                csprng_initialize_LOCO_SHAKE(
                    csprng_input,
                    csprng_input_len,
                    totalSqueezeByteLen,
                    domain_sep);
                csprng_randombytes_LOCO_SHAKE(
                    seed_tree + left_child*SEED_LENGTH_BYTES,
                    2*SEED_LENGTH_BYTES
                );
            }
        }
        start_node += npl[level];
    }

    // Check for correct zero padding in the remaining parth of the seed path to
    // prevent trivial forgery
    uint8_t error = 0;
    for (int i=nodes_used*SEED_LENGTH_BYTES; i<TREE_NODES_TO_STORE*SEED_LENGTH_BYTES; i++) {
        error |= stored_seeds[i];
    }
    return (error == 0);
} /* end regenerate_leaves */
#endif
