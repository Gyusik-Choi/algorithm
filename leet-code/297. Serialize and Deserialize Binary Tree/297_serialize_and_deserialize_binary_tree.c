#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#define MAX_NODES 10000
// '-1000,' 처럼 최대 길이는 6일 수 있고 이게 최대 10000개 있을 수 있어서 6 X 10000.
// 빈 값을 표현할 '#,' 가 최대 10001개(최대 노드 수 + 1) 있을 수 있어서 2 X 10001.
// 그리고 마지막 널 문자 \0 가 있어서 1.
// 모두 더하면 60000 + 20002 + 1 = 80003.
#define BUF_SIZE (8 * MAX_NODES + 3)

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

static char* read_tree(struct TreeNode* node, char* str, int* pos) {
    if (node == NULL) {
        const int len = snprintf(str + *pos, BUF_SIZE- *pos, "#,");
        *pos += len;
        return str;
    }
    const int len = snprintf(str + *pos, BUF_SIZE - *pos, "%d,", node->val);
    *pos += len;
    read_tree(node->left, str, pos);
    read_tree(node->right, str, pos);
    return str;
}

/** Encodes a tree to a single string. */
char* serialize(struct TreeNode* root) {
    char* buffer = malloc(BUF_SIZE);
    int pos = 0;
    read_tree(root, buffer, &pos);
    return buffer;
}

static struct TreeNode* build_tree(char* data, int* pos) {
    if (data[*pos] == '#') {
        *pos += 2;
        return NULL;
    }
    char* end;
    const int val = strtol(data + *pos, &end, 10);
    *pos = (int)(end - data) + 1;
    struct TreeNode* node = create_node(val);
    node->left = build_tree(data, pos);
    node->right = build_tree(data, pos);
    return node;
}

/** Decodes your encoded data to tree. */
struct TreeNode* deserialize(char* data) {
    int pos = 0;
    return build_tree(data, &pos);
}

// Your functions will be called as such:
// char* data = serialize(root);
// deserialize(data);