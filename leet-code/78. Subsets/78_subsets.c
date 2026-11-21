#include <stdlib.h>

struct SubsetList {
    int** subsets;
    int subsets_idx;
    int* subset_sizes;
    int* subset;
    int subset_idx;
};

static void add_subsets(struct SubsetList* list) {
    int* copied_subset = malloc(sizeof(int) * list->subset_idx);
    for (int i = 0; i < list->subset_idx; i++) {
        copied_subset[i] = list->subset[i];
    }
    list->subsets[list->subsets_idx] = copied_subset;
    list->subset_sizes[list->subsets_idx] = list->subset_idx;
    list->subsets_idx++;
}

static void add_subset(struct SubsetList* list, const int num) {
    list->subset[list->subset_idx++] = num;
}

static void remove_subset(struct SubsetList* list) {
    --list->subset_idx;
}

static void get_subsets(int* nums, const int nums_size, const int idx, struct SubsetList* list) {
    add_subsets(list);
    for (int i = idx; i < nums_size; i++) {
        add_subset(list, nums[i]);
        get_subsets(nums, nums_size, i + 1, list);
        remove_subset(list);
    }
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** subsets(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    const int subsets_size = 1 << numsSize;
    struct SubsetList list = {
        .subsets = malloc(sizeof(int*) * subsets_size),
        .subsets_idx = 0,
        .subset_sizes = malloc(sizeof(int) * subsets_size),
        .subset = malloc(sizeof(int) * numsSize),
        .subset_idx = 0,
    };
    get_subsets(nums, numsSize, 0, &list);
    *returnSize = subsets_size;
    *returnColumnSizes = list.subset_sizes;
    free(list.subset);
    return list.subsets;
}
