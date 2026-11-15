#include <stdbool.h>
#include <stdlib.h>

static void get_permutations(
    const int* nums,
    const int nums_size,
    bool* used,
    int** perms,
    int* perms_idx,
    int* perm,
    const int perm_idx
) {
    if (nums_size == perm_idx) {
        int* p = malloc(sizeof(int) * nums_size);
        for (int i = 0; i < nums_size; i++) {
            p[i] = perm[i];
        }
        perms[(*perms_idx)++] = p;
        return;
    }
    for (int i = 0; i < nums_size; i++) {
        if (used[i]) {
            continue;
        }
        perm[perm_idx] = nums[i];
        used[i] = true;
        get_permutations(nums, nums_size, used, perms, perms_idx, perm, perm_idx + 1);
        used[i] = false;
    }
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** permute(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    int size = 1;
    for (int i = 1; i <= numsSize; i++) {
        size *= i;
    }
    bool* used = calloc(numsSize, sizeof(bool));
    int** answer = malloc(sizeof(int*) * size);
    int* perm = malloc(sizeof(int) * numsSize);
    int perms_idx = 0;
    get_permutations(nums, numsSize, used, answer, &perms_idx, perm, 0);
    free(used);
    free(perm);
    *returnSize = size;
    *returnColumnSizes = malloc(sizeof(int) * size);
    for (int i = 0; i < size; i++) {
        (*returnColumnSizes)[i] = numsSize;
    }
    return answer;
}