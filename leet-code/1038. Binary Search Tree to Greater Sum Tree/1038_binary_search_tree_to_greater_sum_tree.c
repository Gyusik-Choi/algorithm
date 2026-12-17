#include <stddef.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

static int sums = 0;

static struct TreeNode* toGst(struct TreeNode* node) {
    if (node == NULL) {
        return NULL;
    }
    toGst(node->right);
    node->val += sums;
    sums = node->val;
    toGst(node->left);
    return node;
}

struct TreeNode* bstToGst(struct TreeNode* root) {
    sums = 0;
    return toGst(root);
}