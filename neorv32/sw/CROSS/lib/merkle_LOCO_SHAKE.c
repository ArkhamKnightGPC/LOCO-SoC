#include <stdint.h>
#include "string.h"
#include "parameters.h"

#include "merkle_tree.h"
#include "merkle_tree_LOCO_SHAKE.h"

#include "csprng_hash.h"
#include "csprng_hash_LOCO_SHAKE.h"

#if defined(NO_TREES)

#define TO_PUBLISH 1
#define NOT_TO_PUBLISH 0

void tree_root_LOCO_SHAKE(
    uint8_t root[HASH_DIGEST_LENGTH],
    uint8_t leaves[T][HASH_DIGEST_LENGTH]
){

   int remainders[4] = {0};
   if(T%4 > 0){ remainders[0] = 1; }
   if(T%4 > 1){ remainders[1] = 1; }
   if(T%4 > 2){ remainders[2] = 1; }

   uint8_t hash_input[4*HASH_DIGEST_LENGTH];

   int offset = 0;
   for (int i = 0; i < 4; i++){
       hash_LOCO_SHAKE(&hash_input[i*HASH_DIGEST_LENGTH],leaves[(T/4)*i+offset],(T/4+remainders[i])*HASH_DIGEST_LENGTH, HASH_DOMAIN_SEP_CONST);
       offset += remainders[i];
   }

   hash_LOCO_SHAKE(root,hash_input,sizeof(hash_input), HASH_DOMAIN_SEP_CONST);
}

uint8_t recompute_root_LOCO_SHAKE(
    uint8_t root[HASH_DIGEST_LENGTH],
    uint8_t recomputed_leaves[T][HASH_DIGEST_LENGTH],
    const uint8_t mtp[W*HASH_DIGEST_LENGTH],
    const uint8_t leaves_to_reveal[T]
){
    uint16_t published = 0;
    for(int i=0; i<T; i++){
       if(leaves_to_reveal[i] == TO_PUBLISH){
          memcpy(&recomputed_leaves[i],
                 &mtp[HASH_DIGEST_LENGTH*published],
                 HASH_DIGEST_LENGTH);
          published++;
       }
    }
    tree_root_LOCO_SHAKE(root,recomputed_leaves);
    return 1;
}

#else

#define PARENT(i) ( ((i)%2) ? (((i)-1)/2) : (((i)-2)/2) )
#define SIBLING(i) ( ((i)%2) ? (i)+1 : (i)-1 )

#define CHALLENGE_PROOF_VALUE 0
#define NOT_COMPUTED 0
#define COMPUTED 1

/*****************************************************************************/
void tree_root_LOCO_SHAKE(
    uint8_t root[HASH_DIGEST_LENGTH],
    unsigned char tree[NUM_NODES_MERKLE_TREE *HASH_DIGEST_LENGTH],
    unsigned char leaves[T][HASH_DIGEST_LENGTH]
){
    /* off contains the offsets required to move between two layers in order
     * to compensate for the truncation.
     * npl contains the number of nodes per level.
     * leaves_start_indices contains the index of the leftmost leaf of each full binary subtree
     */
    const uint16_t off[LOG2(T)+1] = TREE_OFFSETS;
    const uint16_t npl[LOG2(T)+1] = TREE_NODES_PER_LEVEL;
    const uint16_t leaves_start_indices[TREE_SUBROOTS] = TREE_LEAVES_START_INDICES;

    /* Place the commitments on the (unbalanced-) Merkle tree using helper arrays for indexing */
    place_cmt_on_leaves(tree, leaves);

    /* Start hashing the nodes from right to left, starting always with
     * the left-child node */
    unsigned int start_node = leaves_start_indices[0];
    for (int level=LOG2(T); level>0; level--) {
        for (int i=npl[level]-2; i>=0; i-=2) {
            uint16_t current_node = start_node + i;
            uint16_t parent_node = PARENT(current_node) + (off[level-1] >> 1);

            // Fetch both children
            hash_LOCO_SHAKE(tree + parent_node*HASH_DIGEST_LENGTH,tree+current_node*HASH_DIGEST_LENGTH,2*HASH_DIGEST_LENGTH, HASH_DOMAIN_SEP_CONST);
        }
        start_node -= npl[level-1];
    }

    /* Root is at first position of the tree */
    memcpy(root, tree, HASH_DIGEST_LENGTH);
}

/*****************************************************************************/
uint8_t recompute_root_LOCO_SHAKE(uint8_t root[HASH_DIGEST_LENGTH],
                       uint8_t recomputed_leaves[T][HASH_DIGEST_LENGTH],
                       const uint8_t mtp[HASH_DIGEST_LENGTH*TREE_NODES_TO_STORE],
                       const uint8_t leaves_to_reveal[T])
{
    uint8_t tree[NUM_NODES_MERKLE_TREE * HASH_DIGEST_LENGTH];
    uint8_t flag_tree[NUM_NODES_MERKLE_TREE] = {NOT_COMPUTED};
    uint8_t hash_input[2*HASH_DIGEST_LENGTH];

    place_cmt_on_leaves(tree, recomputed_leaves);
    label_leaves(flag_tree, leaves_to_reveal);

    const uint16_t off[LOG2(T)+1] = TREE_OFFSETS;
    const uint16_t npl[LOG2(T)+1] = TREE_NODES_PER_LEVEL;
    const uint16_t leaves_start_indices[TREE_SUBROOTS] = TREE_LEAVES_START_INDICES;

    unsigned int published = 0;
    unsigned int start_node = leaves_start_indices[0];
    for (int level=LOG2(T); level>0; level--) {
        for (int i=npl[level]-2; i>=0; i-=2) {
            uint16_t current_node = start_node + i;
            uint16_t parent_node = PARENT(current_node) + (off[level-1] >> 1);

            /* Both siblings are unused */
            if (flag_tree[current_node] == NOT_COMPUTED && flag_tree[SIBLING(current_node)] == NOT_COMPUTED) {
                continue;
            }

            /* Process left sibling from the tree if valid, otherwise take it from the merkle proof */
            if (flag_tree[current_node] == COMPUTED) {
                memcpy(hash_input, tree + current_node*HASH_DIGEST_LENGTH, HASH_DIGEST_LENGTH);
            } else {
                memcpy(hash_input, mtp + published*HASH_DIGEST_LENGTH, HASH_DIGEST_LENGTH);
                published++;
            }

            /* Process right sibling from the tree if valid, otherwise take it from the merkle proof */
            if (flag_tree[SIBLING(current_node)] == COMPUTED) {
                memcpy(hash_input + HASH_DIGEST_LENGTH, tree + SIBLING(current_node)*HASH_DIGEST_LENGTH, HASH_DIGEST_LENGTH);
            } else {
                memcpy(hash_input + HASH_DIGEST_LENGTH, mtp + published*HASH_DIGEST_LENGTH, HASH_DIGEST_LENGTH);
                published++;
            }

            /* Hash it and store the digest at the parent node */
            hash_LOCO_SHAKE(tree + parent_node*HASH_DIGEST_LENGTH, hash_input, sizeof(hash_input), HASH_DOMAIN_SEP_CONST);
            flag_tree[parent_node] = COMPUTED;
        }
        start_node -= npl[level-1];
    }

    /* Root is at first position of the tree */
    memcpy(root, tree, HASH_DIGEST_LENGTH);

    // Check for correct zero padding in the remaining parth of the Merkle proof to
    // prevent trivial forgery
    uint8_t error = 0;
    for (int i=published*HASH_DIGEST_LENGTH; i<TREE_NODES_TO_STORE*HASH_DIGEST_LENGTH; i++) {
        error |= mtp[i];
    }
    return (error == 0);
}

#endif