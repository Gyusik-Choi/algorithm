#include <stddef.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

static struct TreeNode* create_node(const int val) {
    struct TreeNode* node = malloc(sizeof(struct TreeNode));
    node->val = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

static struct TreeNode* to_bst(int* nums, const int left, const int right) {
    if (left > right) {
        return NULL;
    }
    if (left == right) {
        return create_node(nums[left]);
    }
    const int mid = left + (right - left) / 2;
    struct TreeNode* cur = create_node(nums[mid]);
    cur->left = to_bst(nums, left, mid - 1);
    cur->right = to_bst(nums, mid + 1, right);
    return cur;
}

struct TreeNode* sortedArrayToBST(int* nums, int numsSize) {
    return to_bst(nums, 0, numsSize - 1);
}