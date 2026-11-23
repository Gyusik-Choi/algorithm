package com.example;

import java.util.*;

public class Programmers43164_4 {
    public String[] solution(String[][] tickets) {
        Map<String, PriorityQueue<String>> map = new HashMap<>();
        for (String[] t : tickets) {
            map.putIfAbsent(t[0], new PriorityQueue<>());
            map.get(t[0]).add(t[1]);
        }
        String start = "ICN";
        Deque<String> q = new LinkedList<>();
        findItinerary(map, q, start);
        q.addFirst(start);
        return q.toArray(String[]::new);
    }

    private void findItinerary(Map<String, PriorityQueue<String>> map, Deque<String> itinerary, String departure) {
        if (!map.containsKey(departure)) {
            return;
        }
        PriorityQueue<String> arrivals = map.get(departure);
        while (!arrivals.isEmpty()) {
            String arrival = arrivals.poll();
            findItinerary(map, itinerary, arrival);
            itinerary.addFirst(arrival);
        }
    }
}
