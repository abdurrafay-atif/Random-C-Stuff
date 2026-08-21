#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <stdbool.h>
#include <unistd.h>

#define PRIME   13  // prime used for step_size()

// represents a key-value pair (key to any type)
// it is up to user to associate specific type with value
typedef struct 
{
    int64_t key;   // key (can modify, but must change aspects of code)
    void *val;      // value (can be any type)
    char status;    // either E (empty), F (filled), or D (deleted)
}
pair_t;

// represents a hash table
// each entry also has a corresponding value 
// implemented using open addressing technique
typedef struct 
{
    pair_t *table;      // table itself
    size_t size;        // # of pairs in table
    size_t capacity;    // capacity
    double resize_lim;  // size / capacity before resize needs to happen
}
hashmap_t;

// functions for initializing a hashmap
bool hashmap_constructor(hashmap_t *hm, size_t capacity, double resize_lim);
void hashmap_fill_empty(hashmap_t *hm);   // fills HashMap with empty slots
void hashmap_destructor(hashmap_t *hm);

// functions for hashing
// these can be modified for any type of key (just change type int to desired type, + update functionality)
int64_t hashcode_generator(int64_t key);                    // generates hash number (may need to be compressed)
uint64_t hashcode_compress(int64_t code, size_t capacity);  // compresses the code to between 0 & capacity - 1
uint64_t hash_function(uint64_t key, size_t capacity);      // function which performs full duty of forming hash code

// standard hashset functions
void hashmap_insert(hashmap_t *hm, int64_t key, void *val);         // returns false if val already in map
bool hashmap_find(hashmap_t *hm, int64_t key);                      // returns false if val not in map
bool hashmap_delete(hashmap_t *hm, int64_t key);                    // returns false if val not in map

// handling collisions
// find_key()
// --> for find() it determines the first spot that is E (empty) and returns that value
// --> for delete() it determines first spot where key is found
// if returns a spot that is empty, in delete() that indicates return false
// if returns a spot that is full, delete() performs the deletion and marks as D (deleted)
// for insert(), we indicate so through boolean inserting
// if inserting = true, we return first removed spot encountered on travel
// if no removed spots on travel just return first empty as usual
uint64_t step_size(int64_t key, size_t capacity);   // hash function for double hashing
int64_t find_key(hashmap_t *hm, uint64_t idx, int64_t key, bool inserting);       

// resizing
double load_factor(hashmap_t *hm);      // indicates how filled up the hashmap is
void hashmap_resize(hashmap_t *hm);     // resize function for when hashmap is too full







#endif