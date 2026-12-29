package com.example;

import java.util.PriorityQueue;

public class KthLargestElementInAnArray215_5 {
    public int findKthLargest(int[] nums, int k) {
        PriorityQueue<Integer> pq = new PriorityQueue<>((a, b) -> b - a);
        for (int n : nums) pq.add(n);
        for (int i = 0; i < k - 1; i++) pq.poll();
        return pq.poll();
    }
}
