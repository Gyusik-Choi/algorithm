#include <stddef.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

/**
* Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
int rangeSumBST(struct TreeNode* root, int low, int high) {
    if (root == NULL) {
        return 0;
    }
    int sum = low <= root->val && root->val <= high ? root->val : 0;
    if (low < root->val) {
        sum += rangeSumBST(root->left, low, high);
    }
    if (root->val < high) {
        sum += rangeSumBST(root->right, low, high);
    }
    return sum;
}