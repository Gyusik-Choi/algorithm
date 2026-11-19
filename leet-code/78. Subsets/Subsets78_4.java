package com.example;

import java.util.ArrayList;
import java.util.List;

public class Subsets78_4 {
    public List<List<Integer>> subsets(int[] nums) {
        List<List<Integer>> subsets = new ArrayList<>();
        addSubsets(nums, 0, subsets, new ArrayList<>());
        return subsets;
    }

    private void addSubsets(int[] nums, int idx, List<List<Integer>> subsets, List<Integer> subset) {
        subsets.add(new ArrayList<>(subset));
        for (int i = idx; i < nums.length; i++) {
            subset.add(nums[i]);
            addSubsets(nums, i + 1, subsets, subset);
            subset.removeLast();
        }
    }
}
