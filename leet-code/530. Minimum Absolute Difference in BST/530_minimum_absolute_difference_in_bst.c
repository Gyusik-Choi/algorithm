#include <stdbool.h>
#include <stddef.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

static struct TreeNode* arr[100000];
static int size = 0;

static void stack_push(struct TreeNode* node) {
    arr[size++] = node;
}

static struct TreeNode* stack_pop(void) {
    return arr[--size];
}

static bool stack_is_empty(void) {
    return size == 0;
}

static int get_min(const int a, const int b) {
    return a > b ? b : a;
}

int getMinimumDifference(struct TreeNode* root) {
    int min_diff = 100000;
    int prev = 200000;
    while (!stack_is_empty() || root != NULL) {
        while (root != NULL) {
            stack_push(root);
            root = root->right;
        }
        root = stack_pop();
        min_diff = get_min(min_diff, prev - root->val);
        prev = root->val;
        root = root->left;
    }
    return min_diff;
}