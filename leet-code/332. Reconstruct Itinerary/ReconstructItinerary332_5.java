package com.example;

import java.util.*;

public class ReconstructItinerary332_5 {
    public List<String> findItinerary(List<List<String>> tickets) {
        Map<String, PriorityQueue<String>> map = new HashMap<>();
        for (List<String> ticket : tickets) {
            map.putIfAbsent(ticket.getFirst(), new PriorityQueue<>());
            map.get(ticket.getFirst()).add(ticket.getLast());
        }
        List<String> itinerary = new ArrayList<>();
        findItinerary(map, itinerary, "JFK");
        itinerary.add("JFK");
        return itinerary.reversed();
    }

    private void findItinerary(Map<String, PriorityQueue<String>> map, List<String> course, String start) {
        if (!map.containsKey(start)) return;
        PriorityQueue<String> pq = map.get(start);
        while (!pq.isEmpty()) {
            String departure = pq.poll();
            findItinerary(map, course, departure);
            course.add(departure);
        }
    }
}

//package com.example;
//
//import java.util.*;
//
//public class ReconstructItinerary332_5 {
//    public List<String> findItinerary(List<List<String>> tickets) {
//        Map<String, PriorityQueue<String>> map = new HashMap<>();
//        for (List<String> ticket : tickets) {
//            map.putIfAbsent(ticket.getFirst(), new PriorityQueue<>());
//            map.get(ticket.getFirst()).add(ticket.getLast());
//        }
//        List<String> itinerary = new ArrayList<>();
//        for (String start : map.get("JFK")) {
//            List<String> course = new ArrayList<>();
//            course.add(start);
//            findItinerary(map, course, start);
//            itinerary.addAll(course.reversed());
//        }
//        itinerary.addFirst("JFK");
//        return itinerary.reversed();
//    }
//
//    private void findItinerary(Map<String, PriorityQueue<String>> map, List<String> course, String start) {
//        if (!map.containsKey(start)) return;
//        PriorityQueue<String> pq = map.get(start);
//        while (!pq.isEmpty()) {
//            String departure = pq.poll();
//            course.add(departure);
//            findItinerary(map, course, departure);
//        }
//    }
//}

//package com.example;
//
//import java.util.*;
//
//public class ReconstructItinerary332_5 {
//    public List<String> findItinerary(List<List<String>> tickets) {
//        Map<String, PriorityQueue<String>> map = new HashMap<>();
//        for (List<String> ticket : tickets) {
//            map.putIfAbsent(ticket.getFirst(), new PriorityQueue<>());
//            map.get(ticket.getFirst()).add(ticket.getLast());
//        }
//        List<String> itinerary = new ArrayList<>();
//        findItinerary(map, itinerary, "JFK");
//        itinerary.add("JFK");
//        return itinerary.reversed();
//    }
//
//    private void findItinerary(Map<String, PriorityQueue<String>> map, List<String> itinerary, String start) {
//        if (!map.containsKey(start)) return;
//        PriorityQueue<String> pq = map.get(start);
//        while (!pq.isEmpty()) {
//            String departure = pq.poll();
//            itinerary.add(departure);
//            findItinerary(map, itinerary, departure);
//        }
//    }
//}

//package com.example;
//
//import java.util.ArrayList;
//import java.util.HashMap;
//import java.util.List;
//import java.util.Map;
//
//public class ReconstructItinerary332_5 {
//    public List<String> findItinerary(List<List<String>> tickets) {
//        int count = tickets.size();
//        Map<String, Map<String, Integer>> map = new HashMap<>();
//        for (List<String> ticket : tickets) {
//            String departure = ticket.getFirst();
//            String arrival = ticket.getLast();
//            Map<String, Integer> value;
//            if (!map.containsKey(departure)) {
//                value = new HashMap<>();
//            } else {
//                value = map.get(departure);
//            }
//            value.put(arrival, value.getOrDefault(arrival, 0) + 1);
//            map.put(departure, value);
//        }
//        List<List<String>> candidates = new ArrayList<>();
//        String start = "JFK";
//        List<String> itinerary = new ArrayList<>();
//        itinerary.add(start);
//        findItinerary(map, start, candidates, itinerary, count, 0);
//        return candidates.getFirst();
//    }
//
//    private boolean findItinerary(Map<String, Map<String, Integer>> map,
//                                  String start,
//                                  List<List<String>> candidates,
//                                  List<String> itinerary,
//                                  int total,
//                                  int cur) {
//        if (total == cur) {
//            candidates.add(new ArrayList<>(itinerary));
//            return true;
//        }
//        if (!map.containsKey(start)) {
//            return false;
//        }
//        Map<String, Integer> value = map.get(start);
//        List<String> list = value.keySet().stream().sorted().toList();
//        for (String key : list) {
//            int v = value.get(key);
//            if (v == 0) {
//                continue;
//            }
//            v--;
//            value.put(key, v);
//            map.put(start, value);
//            itinerary.add(key);
//            if (findItinerary(map, key, candidates, itinerary, total, cur + 1)) {
//                return true;
//            }
//            v++;
//            value.put(key, v);
//            map.put(start, value);
//            itinerary.removeLast();
//        }
//        return false;
//    }
//}
