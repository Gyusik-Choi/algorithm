package com.example;

import java.util.*;
import java.util.stream.IntStream;

public class CourseSchedule207_6 {
    public boolean canFinish(int numCourses, int[][] prerequisites) {
        int[] levels = new int[numCourses];
        Map<Integer, List<Integer>> map = new HashMap<>();
        for (int[] pre : prerequisites) {
            levels[pre[0]] += 1;
            map.putIfAbsent(pre[1], new ArrayList<>());
            map.get(pre[1]).add(pre[0]);
        }
        List<Integer> next = IntStream.range(0, levels.length).filter(i -> levels[i] == 0).boxed().toList();
        if (next.isEmpty()) return false;
        Deque<Integer> deq = new ArrayDeque<>(next);
        while (!deq.isEmpty()) {
            Integer start = deq.poll();
            if (!map.containsKey(start)) continue;
            for (Integer end : map.get(start)) {
                levels[end] -= 1;
                if (levels[end] == 0) {
                    deq.add(end);
                }
            }
        }
        for (int level : levels) {
            if (level > 0) {
                return false;
            }
        }
        return true;
    }
}
