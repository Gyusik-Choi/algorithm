#include "mst_prim.h"
#include <stdlib.h>
#include <stdbool.h>

struct Node {
    int vertex;
    int cost;
};

struct MinHeap {
    struct Node* arr;
    int size;
    int capacity;
};

static struct Node create_node(const int vertex, const int cost) {
    const struct Node node = {.vertex = vertex, .cost = cost};
    return node;
}

static struct MinHeap* create_heap(const int capacity) {
    struct MinHeap* heap = malloc(sizeof(struct MinHeap));
    heap->arr = calloc(capacity, sizeof(struct Node));
    heap->arr[0] = create_node(0, 0);
    heap->size = 1;
    heap->capacity = capacity;
    return heap;
}

static void swap(struct Node* arr, const int idx1, const int idx2) {
    const struct Node tmp = arr[idx1];
    arr[idx1] = arr[idx2];
    arr[idx2] = tmp;
}

static bool is_full(const struct MinHeap* heap) {
    return heap->size == heap->capacity;
}

static void increase_capacity(struct MinHeap* heap) {
    const int new_capacity = heap->capacity << 1;
    struct Node* tmp = realloc(heap->arr, new_capacity * sizeof(struct Node));
    if (tmp == NULL) {
        return;
    }
    heap->arr = tmp;
    heap->capacity = new_capacity;
}

static void heap_push(struct MinHeap* heap, const struct Node node) {
    if (is_full(heap)) {
        increase_capacity(heap);
    }
    heap->arr[heap->size++] = node;
    int child = heap->size - 1;
    while (child > 1) {
        const int parent = child / 2;
        if (heap->arr[parent].cost > heap->arr[child].cost) {
            swap(heap->arr, parent, child);
            child = parent;
        } else {
            break;
        }
    }
}

static void heapify(struct MinHeap* heap, const int idx) {
    int parent = idx;
    const int left = parent * 2;
    const int right = parent * 2 + 1;
    if (heap->size > left && heap->arr[parent].cost > heap->arr[left].cost) {
        parent = left;
    }
    if (heap->size > right && heap->arr[parent].cost > heap->arr[right].cost) {
        parent = right;
    }
    if (idx != parent) {
        swap(heap->arr, idx, parent);
        heapify(heap, parent);
    }
}

static bool is_empty(const struct MinHeap* heap) {
    return heap->size == 1;
}

static struct Node heap_pop(struct MinHeap* heap) {
    if (is_empty(heap)) {
        return create_node(-1, -1);
    }
    const struct Node pop_node = heap->arr[1];
    swap(heap->arr, 1, heap->size - 1);
    heap->size--;
    heapify(heap, 1);
    return pop_node;
}

int mst(const int n, int data[][3], const int data_length) {
    int* size = calloc(n, sizeof(int));
    for (int i = 0; i < data_length; i++) {
        size[data[i][0]]++;
        size[data[i][1]]++;
    }
    struct Node** map = malloc(sizeof(struct Node*) * n);
    for (int i = 0; i < n; i++) {
        map[i] = malloc(sizeof(struct Node) * size[i]);
    }
    int* idx = calloc(n, sizeof(int));
    for (int i = 0; i < data_length; i++) {
        const int* item = data[i];
        const int from = item[0];
        const int to = item[1];
        const int cost = item[2];
        map[from][idx[from]++] = create_node(to, cost);
        map[to][idx[to]++] = create_node(from, cost);
    }
    int sums = 0;
    int count = 0;
    bool* visit = calloc(n, sizeof(bool));
    struct MinHeap* heap = create_heap(data_length + 1);
    heap_push(heap, create_node(0, 0));
    while (!is_empty(heap)) {
        const struct Node departure = heap_pop(heap);
        if (visit[departure.vertex]) {
            continue;
        }
        visit[departure.vertex] = true;
        sums += departure.cost;
        count++;
        if (count == n) {
            break;
        }
        for (int i = 0; i < size[departure.vertex]; i++) {
            const struct Node arrival = map[departure.vertex][i];
            if (visit[arrival.vertex]) {
                continue;
            }
            heap_push(heap, arrival);
        }
    }
    for (int i = 0; i < n; i++) {
        free(map[i]);
    }
    free(map);
    free(size);
    free(idx);
    free(visit);
    free(heap->arr);
    free(heap);
    return count == n ? sums : -1;
}