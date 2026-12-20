#include <stddef.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

static const int MAX_NUM = 100000;
static int min_diff;
static int prev;

static int get_min(const int a, const int b) {
    return a > b ? b : a;
}

static void traverse_tree(struct TreeNode* node) {
    if (node == NULL) {
        return;
    }
    traverse_tree(node->right);
    min_diff = get_min(min_diff, prev - node->val);
    prev = node->val;
    traverse_tree(node->left);
}

int minDiffInBST(struct TreeNode* root) {
    min_diff = MAX_NUM;
    prev = MAX_NUM * 2;
    traverse_tree(root);
    return min_diff;
}