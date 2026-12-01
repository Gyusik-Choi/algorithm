package com.example;

public class DiameterOfBinaryTree543_5 {
    private static int diameter;

    public int diameterOfBinaryTree(TreeNode root) {
        diameter = 0;
        getDiameter(root);
        return diameter;
    }

    private int getDiameter(TreeNode root) {
        if (root == null) return 0;
        int left = getDiameter(root.left);
        int right = getDiameter(root.right);
        diameter = Math.max(diameter, left + right);
        return Math.max(left, right) + 1;
    }
}
