package com.example;

public class LongestUnivaluePath687_6 {
    private int longest;

    public int longestUnivaluePath(TreeNode root) {
        longest = 0;
        findLongestUnivaluePath(root);
        return longest;
    }

    private int findLongestUnivaluePath(TreeNode node) {
        if (node == null) return 0;
        int left = findLongestUnivaluePath(node.left);
        int right = findLongestUnivaluePath(node.right);
        int leftLength = sameWithLeftChild(node) ? left + 1 : 0;
        int rightLength = sameWithRightChild(node) ? right + 1 : 0;
        longest = Math.max(longest, leftLength + rightLength);
        return Math.max(leftLength, rightLength);
    }

    private boolean sameWithLeftChild(TreeNode node) {
        return node.left != null && node.left.val == node.val;
    }

    private boolean sameWithRightChild(TreeNode node) {
        return node.right != null && node.right.val == node.val;
    }
}
