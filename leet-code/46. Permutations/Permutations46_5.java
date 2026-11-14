package com.example;

import java.util.ArrayList;
import java.util.List;

public class Permutations46_5 {
    public List<List<Integer>> permute(int[] nums) {
        List<List<Integer>> answer = new ArrayList<>();
        getPermutations(nums, new boolean[nums.length], answer, new ArrayList<>());
        return answer;
    }

    private void getPermutations(int[] nums, boolean[] used, List<List<Integer>> perms, List<Integer> perm) {
        if (nums.length == perm.size()) {
            perms.add(new ArrayList<>(perm));
            return;
        }
        for (int i = 0; i < nums.length; i++) {
            if (used[i]) {
                continue;
            }
            perm.add(nums[i]);
            used[i] = true;
            getPermutations(nums, used, perms, perm);
            perm.removeLast();
            used[i] = false;
        }
    }
}
