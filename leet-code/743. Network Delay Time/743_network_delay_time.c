#include <stdbool.h>
#include <stdlib.h>

struct Pair {
    int node;
    int time;
};

static struct Pair create_pair(const int node, const int time) {
    const struct Pair pair = {.node = node, .time = time};
    return pair;
}

struct PriorityQueue {
    struct Pair arr[6001];
    int size;
};

static void sift_up(struct PriorityQueue* pq, const int idx) {
    if (idx > 1 && pq->arr[idx / 2].time > pq->arr[idx].time) {
        const struct Pair tmp = pq->arr[idx];
        pq->arr[idx] = pq->arr[idx / 2];
        pq->arr[idx / 2] = tmp;
        sift_up(pq, idx / 2);
    }
}

static void add(struct PriorityQueue* pq, const struct Pair p) {
    pq->arr[++pq->size] = p;
    sift_up(pq, pq->size);
}

static void sift_down(struct PriorityQueue* pq, const int idx) {
    int parent = idx;
    const int left_child = parent * 2;
    const int right_child = parent * 2 + 1;
    if (left_child <= pq->size && pq->arr[left_child].time < pq->arr[parent].time) {
        parent = left_child;
    }
    if (right_child <= pq->size && pq->arr[right_child].time < pq->arr[parent].time) {
        parent = right_child;
    }
    if (idx != parent) {
        const struct Pair tmp = pq->arr[idx];
        pq->arr[idx] = pq->arr[parent];
        pq->arr[parent] = tmp;
        sift_down(pq, parent);
    }
}

static struct Pair poll(struct PriorityQueue* pq) {
    if (pq->size == 0) {
        return create_pair(-1, -1);
    }
    const struct Pair p = pq->arr[1];
    pq->arr[1] = pq->arr[pq->size];
    pq->size--;
    sift_down(pq, 1);
    return p;
}

static bool is_empty(const struct PriorityQueue* pq) {
    return pq->size == 0;
}

struct Graph {
    struct Pair arr[101];
    int size;
};

int networkDelayTime(int** times, int timesSize, int* timesColSize, int n, int k) {
    struct Graph graph[101] = {0};
    for (int i = 0; i < timesSize; i++) {
        const int* t = times[i];
        const int outer = t[0];
        const int inner = graph[outer].size;
        graph[outer].arr[inner].node = t[1];
        graph[outer].arr[inner].time = t[2];
        graph[outer].size++;
    }
    int delay_time = 0;
    int visit_count = 0;
    bool visited[101] = {false};
    struct PriorityQueue pq = {0};
    add(&pq, create_pair(k, 0));
    while (!is_empty(&pq)) {
        const struct Pair p = poll(&pq);
        const int departure = p.node;
        const int departure_time = p.time;
        if (visited[departure]) continue;
        delay_time = departure_time;
        visit_count++;
        visited[departure] = true;
        const int length = graph[departure].size;
        for (int i = 0; i < length; i++) {
            const int arrival = graph[departure].arr[i].node;
            const int arrival_time = graph[departure].arr[i].time;
            if (visited[arrival]) continue;
            add(&pq, create_pair(arrival, departure_time + arrival_time));
        }
    }
    return visit_count == n ? delay_time : -1;
}