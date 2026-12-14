#include <stdlib.h>

/**
* Note: The returned array must be malloced, assume caller calls free().
 */
int* findMinHeightTrees(int n, int** edges, int edgesSize, int* edgesColSize, int* returnSize) {
    if (n == 1) {
        int* arr = calloc(1, sizeof(int));
        *returnSize = 1;
        return arr;
    }

    // 차수
    int* degree = calloc(n, sizeof(int));
    for (int i = 0; i < edgesSize; i++) {
        degree[edges[i][0]]++;
        degree[edges[i][1]]++;
    }

    // 간선 정보
    int** graph = calloc(n, sizeof(int*));
    for (int i = 0; i < n; i++) {
        graph[i] = calloc(degree[i], sizeof(int));
    }

    // 노드마다 다음에 쓸 칸의 위치
    int* neighbors = calloc(n, sizeof(int));
    for (int i = 0; i < edgesSize; i++) {
        const int a = edges[i][0];
        const int b = edges[i][1];
        graph[a][neighbors[a]++] = b;
        graph[b][neighbors[b]++] = a;
    }

    int treeCount = n;
    int* to_remove = calloc(n, sizeof(int));
    int to_remove_size = 0;
    for (int i = 0; i < n; i++) {
        if (degree[i] == 1) {
            to_remove[to_remove_size++] = i;
        }
    }

    while (treeCount > 2) {
        treeCount -= to_remove_size;
        // 이웃한 노드가 1개인 노드만 to_remove 에 담기기 때문에
        // temp 의 크기는 to_remove_size 를 넘지 않는다
        int* temp = calloc(to_remove_size, sizeof(int));
        int temp_size = 0;
        for (int i = 0; i < to_remove_size; i++) {
            const int leaf = to_remove[i];
            degree[leaf]--;
            for (int j = 0; j < neighbors[leaf]; j++) {
                if (--degree[graph[leaf][j]] == 1) {
                    temp[temp_size++] = graph[leaf][j];
                }
            }
        }
        free(to_remove);
        to_remove = temp;
        to_remove_size = temp_size;
    }

    *returnSize = to_remove_size;
    free(degree);
    for (int i = 0; i < n; i++) {
        free(graph[i]);
    }
    free(graph);
    free(neighbors);
    return to_remove;
}