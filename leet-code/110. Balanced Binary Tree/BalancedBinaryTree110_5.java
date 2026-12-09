package com.example;

public class BalancedBinaryTree110_5 {
    private static final int NOT_BALANCED = -1;

    public boolean isBalanced(TreeNode root) {
        return getHeight(root) != NOT_BALANCED;
    }

    private int getHeight(TreeNode node) {
        if (node == null) return 0;
        int left = getHeight(node.left);
        if (left == NOT_BALANCED) return NOT_BALANCED;
        int right = getHeight(node.right);
        if (right == NOT_BALANCED) return NOT_BALANCED;
        if (Math.abs(left - right) > 1) return NOT_BALANCED;
        return Math.max(left, right) + 1;
    }
}
