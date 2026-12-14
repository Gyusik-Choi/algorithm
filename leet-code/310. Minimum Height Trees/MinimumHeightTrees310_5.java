package com.example;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public class MinimumHeightTrees310_5 {
    public List<Integer> findMinHeightTrees(int n, int[][] edges) {
        if (n == 1) return List.of(0);
        Map<Integer, List<Integer>> map = new HashMap<>();
        int[] degree = new int[n];
        for (int[] e : edges) {
            map.putIfAbsent(e[0], new ArrayList<>());
            map.putIfAbsent(e[1], new ArrayList<>());
            map.get(e[0]).add(e[1]);
            map.get(e[1]).add(e[0]);
            degree[e[0]]++;
            degree[e[1]]++;
        }
        int size = n;
        List<Integer> toRemove = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            if (degree[i] == 1) {
                toRemove.add(i);
            }
        }
        while (size > 2) {
            size -= toRemove.size();
            List<Integer> temp = new ArrayList<>();
            for (Integer i : toRemove) {
                degree[i]--;
                for (Integer neighbor : map.get(i)) {
                    if (--degree[neighbor] == 1) {
                        temp.add(neighbor);
                    }
                }
            }
            toRemove = temp;
        }
        return toRemove;
    }
}

//package com.example;
//
//import java.util.ArrayList;
//import java.util.HashMap;
//import java.util.List;
//import java.util.Map;
//
//public class MinimumHeightTrees310_5 {
//    public List<Integer> findMinHeightTrees(int n, int[][] edges) {
//        if (n == 1) return List.of(0);
//        Map<Integer, List<Integer>> map = new HashMap<>();
//        for (int[] e : edges) {
//            map.putIfAbsent(e[0], new ArrayList<>());
//            map.putIfAbsent(e[1], new ArrayList<>());
//            map.get(e[0]).add(e[1]);
//            map.get(e[1]).add(e[0]);
//        }
//        int size = n;
//        List<Integer> toRemove = new ArrayList<>();
//        for (int i = 0; i < n; i++) {
//            if (map.containsKey(i) && map.get(i).size() == 1) {
//                toRemove.add(i);
//            }
//        }
//        while (size > 2) {
//            size -= toRemove.size();
//            List<Integer> temp = new ArrayList<>();
//            for (Integer i : toRemove) {
//                Integer counter = map.get(i).getFirst();
//                map.remove(i);
//                map.get(counter).remove(i);
//                if (map.get(counter).size() == 1) {
//                    temp.add(counter);
//                }
//            }
//            toRemove = temp;
//        }
//        return toRemove;
//    }
//}

//package com.example;
//
//import java.util.ArrayList;
//import java.util.HashMap;
//import java.util.List;
//import java.util.Map;
//
//public class MinimumHeightTrees310_5 {
//    public List<Integer> findMinHeightTrees(int n, int[][] edges) {
//        if (n == 1) return List.of(0);
//        Map<Integer, List<Integer>> map = new HashMap<>();
//        for (int[] e : edges) {
//            map.putIfAbsent(e[0], new ArrayList<>());
//            map.putIfAbsent(e[1], new ArrayList<>());
//            map.get(e[0]).add(e[1]);
//            map.get(e[1]).add(e[0]);
//        }
//        while (map.size() > 2) {
//            List<Integer> toRemove = new ArrayList<>();
//            for (Map.Entry<Integer, List<Integer>> entry : map.entrySet()) {
//                if (entry.getValue().size() == 1) {
//                    toRemove.add(entry.getKey());
//                }
//            }
//            for (Integer i : toRemove) {
//                Integer counter = map.get(i).getFirst();
//                map.remove(i);
//                map.get(counter).remove(i);
//            }
//        }
//        return map.keySet().stream().toList();
//    }
//}
