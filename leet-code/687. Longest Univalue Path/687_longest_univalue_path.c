#include <stddef.h>
#include <stdbool.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

static int get_max(const int a, const int b) {
    return a > b ? a : b;
}

static bool same_with_left_child(const struct TreeNode* node) {
    return node->left != NULL && node->left->val == node->val;
}

static bool same_with_right_child(const struct TreeNode* node) {
    return node->right != NULL && node->right->val == node->val;
}

static int find_longest_univalue_path(const struct TreeNode* node, int* longest) {
    if (node == NULL) {
        return 0;
    }
    const int left = find_longest_univalue_path(node->left, longest);
    const int right = find_longest_univalue_path(node->right, longest);
    const int left_length = same_with_left_child(node) ? left + 1 : 0;
    const int right_length = same_with_right_child(node) ? right + 1 : 0;
    *longest = get_max(*longest, left_length + right_length);
    return get_max(left_length, right_length);
}

int longestUnivaluePath(struct TreeNode* root) {
    int longest = 0;
    find_longest_univalue_path(root, &longest);
    return longest;
}