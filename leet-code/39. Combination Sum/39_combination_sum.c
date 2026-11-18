#include <stdlib.h>

struct CombinationList {
    int** combs;
    int combs_idx;
    int* sizes;
    int* comb;
    int comb_idx;
    int combs_capacity;
    int comb_capacity;
    int* candidates;
    int candidates_size;
    int target;
};

static void add_comb(struct CombinationList* combs) {
    int* new_comb = malloc(sizeof(int) * combs->comb_idx);
    for (int i = 0; i < combs->comb_idx; i++) {
        new_comb[i] = combs->comb[i];
    }
    combs->combs[combs->combs_idx] = new_comb;
    combs->sizes[combs->combs_idx] = combs->comb_idx;
    combs->combs_idx++;
    if (combs->combs_idx == combs->combs_capacity) {
        const int new_capacity = combs->combs_capacity * 2;
        int** new_combs = realloc(combs->combs, sizeof(int*) * new_capacity);
        int* new_sizes = realloc(combs->sizes, sizeof(int) * new_capacity);
        combs->combs = new_combs;
        combs->sizes = new_sizes;
        combs->combs_capacity *= 2;
    }
}

static void add(struct CombinationList* combs, const int value) {
    combs->comb[combs->comb_idx++] = value;
    if (combs->comb_idx >= combs->comb_capacity) {
        const int new_capacity = combs->comb_capacity * 2;
        int* new_comb = realloc(combs->comb, sizeof(int) * new_capacity);
        combs->comb = new_comb;
        combs->comb_capacity = new_capacity;
    }
}

static void pop(struct CombinationList* combs) {
    --combs->comb_idx;
}

static void get_combination_sums(struct CombinationList* combs, const int idx, const int sum) {
    if (combs->target == sum) {
        add_comb(combs);
        return;
    }
    for (int i = idx; i < combs->candidates_size; i++) {
        const int candidate = combs->candidates[i];
        if (combs->target < sum + candidate) {
            break;
        }
        add(combs, candidate);
        get_combination_sums(combs, i, sum + candidate);
        pop(combs);
    }
}

static int compare(const void* a, const void* b) {
    const int x = *(const int*)a;
    const int y = *(const int*)b;
    return (x > y) - (x < y);
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** combinationSum(int* candidates, int candidatesSize, int target, int* returnSize, int** returnColumnSizes) {
    qsort(candidates, candidatesSize, sizeof(int), compare);
    struct CombinationList combs = {
        .combs = malloc(sizeof(int*) * 16),
        .combs_idx = 0,
        .sizes = malloc(sizeof(int) * 16),
        .comb = malloc(sizeof(int) * 16),
        .comb_idx = 0,
        .combs_capacity = 16,
        .comb_capacity = 16,
        .candidates = candidates,
        .candidates_size = candidatesSize,
        .target = target
    };
    get_combination_sums(&combs, 0, 0);
    *returnSize = combs.combs_idx;
    *returnColumnSizes = malloc(sizeof(int) * combs.combs_idx);
    for (int i = 0; i < combs.combs_idx; i++) {
        (*returnColumnSizes)[i] = combs.sizes[i];
    }
    free(combs.comb);
    free(combs.sizes);
    return combs.combs;
}