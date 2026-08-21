#include "hashtable.h"

// allocates memory for hashmap key-set
bool hashmap_constructor(hashmap_t *hm, size_t capacity, double resize_lim)
{
    // error handling: resize_lim must be >0 & <1
    if(resize_lim <= 0 || resize_lim >= 1)
    {
        return false;
    }
    // allocation
    hm->table = malloc(sizeof(pair_t) * capacity);  
    // field setting
    hm->size = 0;
    hm->capacity = capacity;
    hm->resize_lim = resize_lim;
    // initialize table with empty values via helper function
    hashmap_fill_empty(hm); 
    return true;
}

// fills each element of the hashmap with char E, which means EMPTY
void hashmap_fill_empty(hashmap_t *hm)
{
    for(int i = 0; i < hm->capacity; i++)
    {
        hm->table[i].status = 'E';
    }
} 

// free()'s all allocated material in hashmap_t from hashmap_constructor()
void hashmap_destructor(hashmap_t *hm)
{
    free(hm->table);
}

// generates hash code for val
// note this just returns the val since we are generating it for int
// but this can be more complex for other data types
uint64_t hashcode_generator(int64_t key)
{
    return key;
}

// compresses the given hash code based on the given capacity
// uses bit manipulation to determine the hash index
uint64_t hashcode_compress(int64_t code, size_t capacity)
{
    return (uint64_t) (code & (capacity - 1));
}

// simply combines functionality of hashcode_generator() & hashcode_compress()
// first calls generator() & then calls compress() to fulfill functionality of function
uint64_t hash_function(uint64_t key, size_t capacity)
{
    return hashcode_compress(hashcode_generator(key), capacity);
}

// inserts the given value into the hashmap
void hashmap_insert(hashmap_t *hm, int64_t key, void *val)
{
    // check if need to resize (based on load factor) and do so if load factor exceeds resize_lim
    if(load_factor(hm) >= hm->resize_lim)
    {
        hashmap_resize(hm);
    }
    // use hash function to calculate index
    uint64_t idx = hash_function(key, hm->capacity);
    // find the index to place this key in via open addressing
    // note that this could be the idx, since it could be empty
    idx = find_key(hm, idx, key, true);
    // place the key-value pair
    hm->table[idx].key = key;
    hm->table[idx].val = val;
    hm->table[idx].status = 'F';
}

// returns true if the key is found in the map
// note code is almost the same as hashmap_insert()
// main diff is find_key() inserting parameter is false (to indicate trying to find)
// and doesn't set parameters but rather only checks that position is filled
bool hashmap_find(hashmap_t *hm, int64_t key)
{
    uint64_t idx = hash_function(key, hm->capacity);
    idx = find_key(hm, idx, key, false);
    return hm->table[idx].status == 'F';
}

// returns true for successful key deletion
// simply finds the key and sets status to removed
bool hashmap_remove(hashmap_t *hm, int64_t key)
{
    // find index
    uint64_t idx = hash_function(key, hm->capacity);
    idx = find_key(hm, idx, key, false);
    // if the slot is empty means element not found, return false
    if(hm->table[idx].status == 'E')
    {
        return false;
    }
    // remove element by simply setting index status to 'D' (deleted)
    hm->table[idx].status == 'D';
    return true;
}

// second hash function for determining step size
// relies on the prime number 13 for variety
uint64_t step_size(int64_t key, size_t capacity)
{
    return (PRIME - (key & PRIME)) & capacity;
}

// main open addressing algorithm for the hash table
// first determines step size via hash function of key
// 
uint64_t find_key(hashmap_t *hm, uint64_t idx, int64_t key, bool inserting)
{
    // determine step size based on key
    uint64_t step = step_size(key, hm->capacity);
    // variable to determine first removed index
    int64_t first_removed = -1;
    // loop until find first empty (or find key, if finding / deleting)
    // if found a removed update first_removed
    while(hm->table[idx].status != 'E' && hm->table[idx].status != key)
    {
        // update to first_removed
        // if already updated ignore
        if(first_removed == -1 && hm->table[idx].status == 'D')
        {
            first_removed = idx;
        }
        // update index, perform modulus with step size if it goes out-of-bounds of capacity
        idx = (idx + step) % hm->capacity;
    }
    // if inserting, return first_removed if != -1
    // if not, just return result index
    if(inserting && first_removed != -1)
    {
        return first_removed;
    }
    return idx;
}

// load factor = size / capacity
// used to determine when to resize
double load_factor(hashmap_t *hm)
{
    return (double) hm->size / hm->capacity;
}

// resize function doubles size of hashmap & rehashes all elements that were in the map
// we only rehash pairs in hm which are FILLED
// we use a separate hashmap structure & set to the original, free()'ing the original
void hashmap_resize(hashmap_t *hm)
{
    // form new larger mapping
    hashmap_t *rehashed;
    hashmap_constructor(hm, hm->capacity * 2, hm->resize_lim);
    // rehash all filled elements
    for(int i = 0; i < hm->capacity; i++)
    {
        if(hm->table[i].status == 'F')
        {
            hashmap_insert(hm, hm->table[i].key, hm->table[i].val);
        }
    }
    // update pointers & free() the old pointer
    hashmap_t *to_delete = hm;
    hm = rehashed;
    hashmap_destructor(to_delete);
}     
