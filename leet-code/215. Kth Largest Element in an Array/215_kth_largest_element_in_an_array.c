#include <stdlib.h>
#include <stdbool.h>

struct MaxHeap {
    int* arr;
    int capacity;
    int size;
};

static void swap(int* arr, const int i, const int j) {
    const int tmp = arr[i];
    arr[i] = arr[j];
    arr[j] = tmp;
}

static struct MaxHeap* create_heap(const int capacity) {
    struct MaxHeap* heap = malloc(sizeof(struct MaxHeap));
    heap->arr = malloc(sizeof(int) * capacity);
    heap->capacity = capacity;
    heap->size = 1;
    heap->arr[0] = -1;
    return heap;
}

static void heap_push(struct MaxHeap* heap, const int val) {
    heap->arr[heap->size++] = val;
    int child = heap->size - 1;
    while (child > 1) {
        const int parent = child / 2;
        if (heap->arr[parent] < heap->arr[child]) {
            swap(heap->arr, parent, child);
            child = parent;
        } else {
            break;
        }
    }
}

static bool is_empty(const struct MaxHeap* heap) {
    return heap->size == 1;
}

static void heapify(struct MaxHeap* heap, const int idx) {
    int parent = idx;
    const int left_child = idx * 2;
    const int right_child = idx * 2 + 1;

    if (left_child < heap->size && heap->arr[parent] < heap->arr[left_child]) {
        parent = left_child;
    }
    if (right_child < heap->size && heap->arr[parent] < heap->arr[right_child]) {
        parent = right_child;
    }
    if (idx != parent) {
        swap(heap->arr, idx, parent);
        heapify(heap, parent);
    }
}

static int heap_pop(struct MaxHeap* heap) {
    if (is_empty(heap)) {
        return -1;
    }
    const int val = heap->arr[1];
    swap(heap->arr, 1, heap->size - 1);
    heap->size--;
    heapify(heap, 1);
    return val;
}

int findKthLargest(int* nums, int numsSize, int k) {
    struct MaxHeap* heap = create_heap(numsSize + 1);
    for (int i = 0; i < numsSize; i++) {
        heap_push(heap, nums[i]);
    }
    for (int i = 0; i < k - 1; i++) {
        heap_pop(heap);
    }
    const int answer = heap_pop(heap);
    free(heap->arr);
    free(heap);
    return answer;
}