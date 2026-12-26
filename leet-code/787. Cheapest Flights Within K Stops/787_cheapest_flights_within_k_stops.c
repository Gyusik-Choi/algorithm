#include <stdlib.h>
#include <stdbool.h>

struct PriorityQueue {
    int (*q)[3];
    int size;
};

static void swap(int* a, int* b) {
    const int tmp[3] = {a[0], a[1], a[2]};
    a[0] = b[0];
    a[1] = b[1];
    a[2] = b[2];
    b[0] = tmp[0];
    b[1] = tmp[1];
    b[2] = tmp[2];
}

static struct PriorityQueue* create_queue(const int length) {
    struct PriorityQueue* q = malloc(sizeof(struct PriorityQueue));
    q->q = malloc(sizeof(int[3]) * length);
    q->size = 0;
    return q;
}

static void push(struct PriorityQueue* q, const int val[3]) {
    q->size++;
    q->q[q->size][0] = val[0];
    q->q[q->size][1] = val[1];
    q->q[q->size][2] = val[2];
    int child = q->size;
    while (child > 1) {
        const int parent = child / 2;
        if (q->q[parent][1] > q->q[child][1]) {
            swap(q->q[parent], q->q[child]);
            child = child / 2;
        } else {
            break;
        }
    }
}

static void re_allocate(struct PriorityQueue* q, const int idx) {
    int parent = idx;
    const int left_child = idx * 2;
    const int right_child = idx * 2 + 1;
    if (q->size >= left_child && q->q[parent][1] > q->q[left_child][1]) {
        parent = left_child;
    }
    if (q->size >= right_child && q->q[parent][1] > q->q[right_child][1]) {
        parent = right_child;
    }
    if (parent != idx) {
        swap(q->q[idx], q->q[parent]);
        re_allocate(q, parent);
    }
}

static void pop(struct PriorityQueue* q, int* from) {
    if (q->size == 0) {
        return;
    }
    from[0] = q->q[1][0];
    from[1] = q->q[1][1];
    from[2] = q->q[1][2];
    swap(q->q[1], q->q[q->size]);
    q->size--;
    re_allocate(q, 1);
}

static bool is_empty(const struct PriorityQueue* q) {
    return q->size == 0;
}

static void free_memory(struct PriorityQueue* q, int*** map, int size[100]) {
    free(q->q);
    free(q);
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < size[i]; j++) {
            free(map[i][j]);
        }
        if (size[i] > 0) {
            free(map[i]);
        }
    }
    free(map);
}

int findCheapestPrice(int n, int** flights, int flightsSize, int* flightsColSize, int src, int dst, int k) {
    int size[100] = {0};
    for (int i = 0; i < flightsSize; i++) {
        size[flights[i][0]]++;
    }
    int*** map = malloc(sizeof(int**) * 100);
    for (int i = 0; i < 100; i++) {
        if (size[i] > 0) {
            map[i] = malloc(sizeof(int*) * size[i]);
            for (int j = 0; j < size[i]; j++) {
                map[i][j] = malloc(sizeof(int) * 2);
            }
        }
    }
    int indexes[100] = {0};
    for (int i = 0; i < flightsSize; i++) {
        const int f = flights[i][0];
        const int t = flights[i][1];
        const int c = flights[i][2];
        map[f][indexes[f]][0] = t;
        map[f][indexes[f]][1] = c;
        indexes[f]++;
    }
    struct PriorityQueue* q = create_queue(flightsSize * (k + 1) + 2);
    int visit_count[100];
    for (int i = 0; i < 100; i++) {
        visit_count[i] = k + 1;
    }
    const int init_value[3] = {src, 0, -1};
    push(q, init_value);
    while (!is_empty(q)) {
        int from[3];
        pop(q, from);
        if (from[0] == dst) {
            free_memory(q, map, size);
            return from[1];
        }
        if (visit_count[from[0]] <= from[2]) {
            continue;
        }
        visit_count[from[0]] = from[2];
        for (int j = 0; j < size[from[0]]; j++) {
            const int* to = map[from[0]][j];
            if (from[2] + 1 == k && to[0] != dst) {
                continue;
            }
            if (visit_count[to[0]] <= from[2] + 1) {
                continue;
            }
            const int new_node[3] = {to[0], from[1] + to[1], from[2] + 1};
            push(q, new_node);
        }
    }
    free_memory(q, map, size);
    return -1;
}