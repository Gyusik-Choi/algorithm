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

static int get_idx(const int* arr, const int arr_size, const int val) {
    for (int i = 0; i < arr_size; i++) {
        if (arr[i] == val) {
            return i;
        }
    }
    return -1;
}

static void copy_int_arr(const int* from, int* to, const int start, const int end) {
    for (int i = 0; i <= end - start; i++) {
        to[i] = from[start + i];
    }
}

static struct TreeNode* build(const int* preorder, const int preorderSize, const int* inorder, const int inorderSize) {
    if (preorderSize == 0) {
        return NULL;
    }
    struct TreeNode* node = create_node(preorder[0]);
    const int idx = get_idx(inorder, inorderSize, preorder[0]);
    const int pre_left_size = idx;
    const int in_left_size = idx;
    const int pre_right_size = preorderSize - idx - 1;
    const int in_right_size = inorderSize - idx - 1;
    int* pre_left = malloc(sizeof(int) * pre_left_size);
    copy_int_arr(preorder, pre_left, 1, idx);
    int* in_left = malloc(sizeof(int) * in_left_size);
    copy_int_arr(inorder, in_left, 0, idx - 1);
    int* pre_right = malloc(sizeof(int) * pre_right_size);
    copy_int_arr(preorder, pre_right, in_left_size + 1, preorderSize - 1);
    int* in_right = malloc(sizeof(int) * in_right_size);
    copy_int_arr(inorder, in_right, idx + 1, inorderSize - 1);
    node->left = build(pre_left, pre_left_size, in_left, in_left_size);
    node->right = build(pre_right, pre_right_size, in_right, in_right_size);
    return node;
}

struct TreeNode* buildTree(int* preorder, int preorderSize, int* inorder, int inorderSize) {
    return build(preorder, preorderSize, inorder, inorderSize);
}