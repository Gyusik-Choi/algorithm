#include <stdbool.h>
#include <stddef.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

static const int NOT_BALANCED = -1;

static int get_max(const int a, const int b) {
    return a > b ? a : b;
}

static int get_abs(const int a) {
    return a < 0 ? -a : a;
}

static int get_height(const struct TreeNode* node) {
    if (node == NULL) {
        return 0;
    }
    const int left = get_height(node->left);
    if (left == NOT_BALANCED) {
        return NOT_BALANCED;
    }
    const int right = get_height(node->right);
    if (right == NOT_BALANCED) {
        return NOT_BALANCED;
    }
    if (get_abs(left - right) > 1) {
        return NOT_BALANCED;
    }
    return get_max(left, right) + 1;
}

/**
* Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
bool isBalanced(struct TreeNode* root) {
    return get_height(root) != NOT_BALANCED;
}