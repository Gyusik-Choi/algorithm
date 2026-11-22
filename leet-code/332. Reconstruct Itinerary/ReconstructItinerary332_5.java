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
