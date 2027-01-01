#include "mst_kruskal.h"
#include <stdlib.h>
#include <stdbool.h>

struct DisjointSet {
    int size;
    int* arr;
    int* rank;
};

static struct DisjointSet* create_set(const int size) {
    struct DisjointSet* ds = malloc(sizeof(struct DisjointSet));
    ds->size = size;
    ds->arr = calloc(size, sizeof(int));
    for (int i = 0; i < size; i++) {
        ds->arr[i] = i;
    }
    ds->rank = calloc(size, sizeof(int));
    return ds;
}

static void make_set(const struct DisjointSet* ds, const int idx, const int value) {
    ds->arr[idx] = value;
}

// find set with path compression
static int find_set(struct DisjointSet* ds, int num) {
    if (ds->arr[num] == num) {
        return num;
    }
    ds->arr[num] = find_set(ds, ds->arr[num]);
    return ds->arr[num];
}

// union by rank
static void union_set(struct DisjointSet* ds, const int num1, const int num2) {
    const int r1 = find_set(ds, num1);
    const int r2 = find_set(ds, num2);
    if (r1 == r2) {
        return;
    }
    if (ds->rank[r1] >= ds->rank[r2]) {
        make_set(ds, r2, r1);
        if (ds->rank[r1] == ds->rank[r2]) {
            ds->rank[r1]++;
        }
    } else {
        make_set(ds, r1, r2);
    }
}

struct Node {
    int from;
    int to;
    int cost;
};

static struct Node create_node(const int from, const int to, const int cost) {
    const struct Node node = {.from = from, .to = to, .cost = cost};
    return node;
}

struct PriorityQueue {
    int size;
    int capacity;
    struct Node* arr;
};

// 0번 인덱스는 사용하지 않고 임의의 값으로 채우기 때문에 함수 호출시 원하는 크기에 1을 더해서 호출해야 한다
static struct PriorityQueue* create_pq(const int capacity) {
    struct PriorityQueue* pq = malloc(sizeof(struct PriorityQueue));
    pq->size = 1;
    pq->capacity = capacity;
    pq->arr = calloc(pq->capacity, sizeof(struct Node));
    pq->arr[0] = create_node(-1, -1, -1);
    return pq;
}

static bool is_full(struct PriorityQueue* pq) {
    return pq->size == pq->capacity;
}

static void increase_capacity(struct PriorityQueue* pq) {
    const int new_capacity = pq->capacity << 1;
    struct Node* new_arr = realloc(pq->arr, new_capacity * sizeof(struct Node));
    pq->arr = new_arr;
    pq->capacity = new_capacity;
}

static void swap(struct PriorityQueue* pq, const int i, const int j) {
    const struct Node tmp = pq->arr[i];
    pq->arr[i] = pq->arr[j];
    pq->arr[j] = tmp;
}

static void push_pq(struct PriorityQueue* pq, const struct Node value) {
    if (is_full(pq)) {
        increase_capacity(pq);
    }
    pq->arr[pq->size++] = value;
    int child = pq->size - 1;
    while (child > 1) {
        const int parent = child / 2;
        if (pq->arr[parent].cost > pq->arr[child].cost) {
            swap(pq, parent, child);
            child = parent;
        } else {
            break;
        }
    }
}

static bool is_empty(const struct PriorityQueue* pq) {
    return pq->size == 1;
}

static void rearrange_pq(struct PriorityQueue* pq, const int idx) {
    int parent = idx;
    const int left = parent * 2;
    const int right = parent * 2 + 1;

    if (pq->size > left && pq->arr[parent].cost > pq->arr[left].cost) {
        parent = left;
    }
    if (pq->size > right && pq->arr[parent].cost > pq->arr[right].cost) {
        parent = right;
    }
    if (idx != parent) {
        swap(pq, idx, parent);
        rearrange_pq(pq, parent);
    }
}

static struct Node pop_pq(struct PriorityQueue* pq) {
    if (is_empty(pq)) {
        return create_node(-1, -1, -1);
    }
    const struct Node node = pq->arr[1];
    swap(pq, 1, pq->size - 1);
    pq->size--;
    rearrange_pq(pq, 1);
    return node;
}

static void free_set_and_pq(struct DisjointSet* set, struct PriorityQueue* pq) {
    free(set->arr);
    free(set->rank);
    free(set);
    free(pq->arr);
    free(pq);
}

int mst_kruskal(const int n, int data[][3], const int data_length) {
    struct DisjointSet* set = create_set(n);
    struct PriorityQueue* pq = create_pq(data_length + 1);
    for (int i = 0; i < data_length; i++) {
        push_pq(pq, create_node(data[i][0], data[i][1], data[i][2]));
    }
    int sums = 0;
    int count = 0;
    while (!is_empty(pq) && count < n - 1) {
        const struct Node node = pop_pq(pq);
        const int aRoot = find_set(set, node.from);
        const int bRoot = find_set(set, node.to);
        if (aRoot == bRoot) {
            continue;
        }
        union_set(set, aRoot, bRoot);
        sums += node.cost;
        count++;
    }
    free_set_and_pq(set, pq);
    return count == n - 1 ? sums : -1;
}