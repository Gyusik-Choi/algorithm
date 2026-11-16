package com.example;

import java.util.ArrayList;
import java.util.List;

public class Combinations77_5 {
    public List<List<Integer>> combine(int n, int k) {
        List<List<Integer>> combinations = new ArrayList<>();
        addCombinations(n, k, 1, combinations, new ArrayList<>());
        return combinations;
    }

    private void addCombinations(int n, int k, int cur, List<List<Integer>> combs, List<Integer> comb) {
        if (k == comb.size()) {
            combs.add(new ArrayList<>(comb));
            return;
        }
        int need = k - comb.size();
        for (int i = cur; i <= n - need + 1; i++) {
            comb.add(i);
            addCombinations(n, k, i + 1, combs, comb);
            comb.removeLast();
        }
    }
}
