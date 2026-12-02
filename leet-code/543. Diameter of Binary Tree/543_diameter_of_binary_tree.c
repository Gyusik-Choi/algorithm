#include <stddef.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

static int get_max(const int a, const int b) {
    return a > b ? a : b;
}

static int calculate_diameter(const struct TreeNode* root, int* diameter) {
    if (root == NULL) {
        return 0;
    }
    const int left = calculate_diameter(root->left, diameter);
    const int right = calculate_diameter(root->right, diameter);
    *diameter = get_max(*diameter, left + right);
    return get_max(left, right) + 1;
}

int diameterOfBinaryTree(struct TreeNode* root) {
    int diameter = 0;
    calculate_diameter(root, &diameter);
    return diameter;
}