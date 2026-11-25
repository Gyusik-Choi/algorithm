#include <stdbool.h>
#include <stdlib.h>

struct Node {
    int* arr;
    int size;
};

static struct Node* create_node(const int capacity) {
    struct Node* node = malloc(sizeof(struct Node));
    node->arr = malloc(capacity * sizeof(int));
    node->size = 0;
    return node;
}

static void free_node(struct Node* node) {
    free(node->arr);
    free(node);
}

struct Queue {
    int* arr;
    int cur;
    int size;
};

static struct Queue* create_queue(const int capacity) {
    struct Queue* queue = malloc(sizeof(struct Queue));
    queue->arr = malloc(capacity * sizeof(int));
    queue->cur = 0;
    queue->size = 0;
    return queue;
}

static bool is_empty_queue(const struct Queue* queue) {
    return queue->cur >= queue->size;
}

static void add_queue(struct Queue* queue, const int value) {
    queue->arr[queue->size++] = value;
}

static int poll_queue(struct Queue* queue) {
    if (is_empty_queue(queue)) {
        return -1;
    }
    return queue->arr[queue->cur++];
}

static void free_queue(struct Queue* queue) {
    free(queue->arr);
    free(queue);
}

static void free_all(struct Queue* queue, struct Node** map, const int num_courses, int* levels) {
    free_queue(queue);
    for (int i = 0; i < num_courses; i++) {
        if (map[i] != NULL) {
            free_node(map[i]);
        }
    }
    free(map);
    free(levels);
}

bool canFinish(int numCourses, int** prerequisites, int prerequisitesSize, int* prerequisitesColSize) {
    int* levels = calloc(numCourses, sizeof(int));
    struct Node** map = calloc(numCourses, sizeof(struct Node*));
    for (int i = 0; i < prerequisitesSize; i++) {
        const int* pre = prerequisites[i];
        levels[pre[0]]++;
        if (map[pre[1]] == NULL) {
            map[pre[1]] = create_node(numCourses);
        }
        map[pre[1]]->arr[map[pre[1]]->size++] = pre[0];
    }
    struct Queue* q = create_queue(numCourses);
    for (int i = 0; i < numCourses; i++) {
        if (levels[i] == 0) {
            add_queue(q, i);
        }
    }
    bool result = true;
    if (is_empty_queue(q)) {
        result = false;
    }
    while (!is_empty_queue(q)) {
        const int departure = poll_queue(q);
        const struct Node* node = map[departure];
        if (node == NULL) {
            continue;
        }
        for (int i = 0; i < node->size; i++) {
            const int arrival = node->arr[i];
            levels[arrival]--;
            if (levels[arrival] == 0) {
                add_queue(q, arrival);
            }
        }
    }
    for (int i = 0; i < numCourses; i++) {
        if (levels[i] > 0) {
            result = false;
            break;
        }
    }
    free_all(q, map, numCourses, levels);
    return result;
}