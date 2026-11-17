package com.example;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class CombinationSum39_5 {
    public List<List<Integer>> combinationSum(int[] candidates, int target) {
        Arrays.sort(candidates);
        List<List<Integer>> combinations = new ArrayList<>();
        addCombinationSum(candidates, target, 0, combinations, new ArrayList<>(), 0);
        return combinations;
    }

    private void addCombinationSum(int[] candidates, int target, int idx, List<List<Integer>> combs, List<Integer> comb, int sum) {
        if (target == sum) {
            combs.add(new ArrayList<>(comb));
            return;
        }
        for (int i = idx; i < candidates.length; i++) {
            int candidate = candidates[i];
            if (candidate + sum > target) {
                break;
            }
            comb.add(candidate);
            addCombinationSum(candidates, target, i, combs, comb, sum + candidate);
            comb.removeLast();
        }
    }
}
