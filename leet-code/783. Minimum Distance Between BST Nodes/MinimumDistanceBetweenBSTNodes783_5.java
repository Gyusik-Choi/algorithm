package com.example.algorithm;

public class MinimumDistanceBetweenBSTNodes783_5 {
    private int minDiff;
    private int prev;

    public int minDiffInBST(TreeNode root) {
        minDiff = Integer.MAX_VALUE;
        prev = Integer.MAX_VALUE;
        traverseTree(root);
        return minDiff;
    }

    private void traverseTree(TreeNode node) {
        if (node == null) return;
        traverseTree(node.right);
        minDiff = Math.min(minDiff, prev - node.val);
        prev = node.val;
        traverseTree(node.left);
    }
}
