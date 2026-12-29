#include <string.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

void flatten(struct TreeNode* root) {
    while (root != NULL) {
        if (root->left != NULL) {
            struct TreeNode* prev = root->left;
            while (prev->right != NULL) {
                prev = prev->right;
            }
            prev->right = root->right;
            root->right = root->left;
            root->left = NULL;
        }
        root = root->right;
    }
}