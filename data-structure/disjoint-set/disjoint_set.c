static void make_set(int* arr, const int idx, const int val) {
    arr[idx] = val;
}

static void init(int* arr, const int arr_size) {
    for (int i = 0; i < arr_size; i++) {
        make_set(arr, i, i);
    }
}

static int find_set(int* arr, const int x) {
    if (arr[x] == x) {
        return arr[x];
    }
    arr[x] = find_set(arr, arr[x]);
    return arr[x];
}

static void union_set(int* arr, const int a, const int b, int* rank) {
    const int x = find_set(arr, a);
    const int y = find_set(arr, b);
    if (x == y) {
        return;
    }
    if (rank[x] >= rank[y]) {
        arr[y] = x;
        if (rank[x] == rank[y]) {
            rank[x]++;
        }
    } else {
        arr[x] = y;
    }
}