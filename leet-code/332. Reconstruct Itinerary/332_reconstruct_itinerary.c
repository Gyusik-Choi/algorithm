#include <stdlib.h>
#include <string.h>

static int compare(const void* a, const void* b) {
    char** x = *(char** const*)a;
    char** y = *(char** const*)b;
    const int c = strcmp(x[0], y[0]);
    if (c != 0) {
        return c;
    }
    return strcmp(x[1], y[1]);
}

static int get_idx(const char* s) {
    return (s[0] - 'A') * 676 + (s[1] - 'A') * 26 + (s[2] - 'A');
}

static void add_itinerary(char*** tickets, char** itinerary, int* size, const char* start, int next[], const int end[]) {
    const int idx = get_idx(start);
    // 티켓의 사용 여부를 판단하기 위해 next 의 값을 증가시킨다
    while (next[idx] < end[idx]) {
        char* arrival = tickets[next[idx]][1];
        next[idx]++;
        add_itinerary(tickets, itinerary, size, arrival, next, end);
        itinerary[(*size)++] = arrival;
    }
}

static void reverse_arr(char** arr, int length) {
    int left = 0;
    int right = length - 1;
    while (left < right) {
        char* temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;
        left++;
        right--;
    }
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** findItinerary(char*** tickets, int ticketsSize, int* ticketsColSize, int* returnSize) {
    int next[17576] = {0};
    int end[17576] = {0};
    qsort(tickets, ticketsSize, sizeof(char**), compare);
    for (int i = 0; i < ticketsSize; i++) {
        const int idx = get_idx(tickets[i][0]);
        if (i == 0 || strcmp(tickets[i - 1][0], tickets[i][0]) != 0) {
            next[idx] = i;
        }
        end[idx] = i + 1;
    }
    char** itinerary = malloc(sizeof(char*) * (ticketsSize + 1));
    int size = 0;
    add_itinerary(tickets, itinerary, &size, "JFK", next, end);
    itinerary[size++] = "JFK";
    reverse_arr(itinerary, size);
    *returnSize = size;
    return itinerary;
}