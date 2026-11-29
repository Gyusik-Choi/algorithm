package com.example;

import java.util.ArrayDeque;
import java.util.Deque;

public class Programmers1844_5 {
    private static final int[] yIdx = new int[]{-1, 0, 1, 0};
    private static final int[] xIdx = new int[]{0, 1, 0, -1};

    public int solution(int[][] maps) {
        Deque<int[]> deq = new ArrayDeque<>();
        deq.add(new int[]{0, 0, 1});
        maps[0][0] = 0;
        int n = maps.length - 1;
        int m = maps[0].length - 1;
        while (!deq.isEmpty()) {
            int[] start = deq.poll();
            for (int i = 0; i < 4; i++) {
                int y = start[0] + yIdx[i];
                int x = start[1] + xIdx[i];
                if (n == y && m == x) return start[2] + 1;
                if (0 > y || y > n || 0 > x || x > m) continue;
                if (maps[y][x] == 0) continue;
                maps[y][x] = 0;
                deq.add(new int[]{y, x, start[2] + 1});
            }
        }
        return -1;
    }
}