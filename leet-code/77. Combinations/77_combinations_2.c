#include <stdlib.h>

struct Combinations {
    int** data;
    int size;
    int capacity;
};

static void push(struct Combinations* combs, int* comb) {
    if (combs->size == combs->capacity) {
        const int new_capacity = combs->capacity << 1;
        int** new_data = realloc(combs->data, sizeof(int*) * new_capacity);
        combs->data = new_data;
        combs->capacity = new_capacity;
    }
    combs->data[combs->size++] = comb;
}

static void add_combinations(const int n, const int k, const int num, struct Combinations* combs, int* comb, const int comb_idx) {
    if (k == comb_idx) {
        int* copied_comb = malloc(sizeof(int) * k);
        for (int i = 0; i < k; i++) {
            copied_comb[i] = comb[i];
        }
        push(combs, copied_comb);
        return;
    }
    for (int i = num; i <= n - (k - comb_idx) + 1; i++) {
        comb[comb_idx] = i;
        add_combinations(n, k, i + 1, combs, comb, comb_idx + 1);
    }
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** combine(int n, int k, int* returnSize, int** returnColumnSizes) {
    struct Combinations combs = { .data = malloc(sizeof(int*) * 16), .size = 0, .capacity = 16 };
    int* comb = malloc(sizeof(int) * k);
    add_combinations(n, k, 1, &combs, comb, 0);
    *returnSize = combs.size;
    *returnColumnSizes = malloc(sizeof(int) * combs.size);
    for (int i = 0; i < combs.size; i++) {
        (*returnColumnSizes)[i] = k;
    }
    free(comb);
    return combs.data;
}