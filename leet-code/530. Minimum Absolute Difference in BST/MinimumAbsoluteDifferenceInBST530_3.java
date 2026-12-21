package com.example;

import java.util.ArrayDeque;
import java.util.Deque;

public class MinimumAbsoluteDifferenceInBST530_3 {
    public int getMinimumDifference(TreeNode root) {
        int minDiff = 100000;
        int prev = 200000;
        Deque<TreeNode> stack = new ArrayDeque<>();
        while (!stack.isEmpty() || root != null) {
            while (root != null) {
                stack.push(root);
                root = root.right;
            }
            root = stack.pop();
            minDiff = Math.min(minDiff, prev - root.val);
            prev = root.val;
            root = root.left;
        }
        return minDiff;
    }
}
