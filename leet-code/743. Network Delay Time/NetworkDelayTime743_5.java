package com.example;

import java.util.*;

public class NetworkDelayTime743_5 {
    public int networkDelayTime(int[][] times, int n, int k) {
        Map<Integer, List<int[]>> map = new HashMap<>();
        for (int[] t : times) {
            map.putIfAbsent(t[0], new ArrayList<>());
            map.get(t[0]).add(new int[]{t[1], t[2]});
        }
        int maxDelayTime = 0;
        int visitCount = 0;
        boolean[] visited = new boolean[n + 1];
        PriorityQueue<int[]> pq = new PriorityQueue<>(Comparator.comparingInt(a -> a[1]));
        pq.add(new int[]{k, 0});
        while (!pq.isEmpty()) {
            int[] departure = pq.poll();
            if (visited[departure[0]]) continue;
            maxDelayTime = departure[1];
            visitCount++;
            visited[departure[0]] = true;
            for (int[] arrival : map.getOrDefault(departure[0], List.of())) {
                if (visited[arrival[0]]) continue;
                pq.add(new int[]{arrival[0], departure[1] + arrival[1]});
            }
        }
        return visitCount == n ? maxDelayTime : -1;
    }
}
