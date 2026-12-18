package com.example;

import java.util.*;

public class SerializeAndDeserializeBinaryTree297_4 {
    private static final int nullNumber = -1001;
    private static final String nullString = "-1001";

    // Encodes a tree to a single string.
    public String serialize(TreeNode root) {
        List<String> list = new ArrayList<>();
        Deque<TreeNode> deq = new ArrayDeque<>();
        deq.add(root == null ? getDefaultNode() : root);
        while (!deq.isEmpty()) {
            TreeNode node = deq.poll();
            list.add(String.valueOf(node.val));
            if (node.val == nullNumber) continue;
            deq.add(node.left == null ? getDefaultNode() : node.left);
            deq.add(node.right == null ? getDefaultNode() : node.right);
        }
        while (!list.isEmpty() && list.getLast().equals(nullString)) {
            list.removeLast();
        }
        return String.join(",", list);
    }

    private TreeNode getDefaultNode() {
        return new TreeNode(nullNumber);
    }

    // Decodes your encoded data to tree.
    public TreeNode deserialize(String data) {
        if (data.isEmpty()) return null;
        List<Integer> list = Arrays.stream(data.split(","))
                .map(Integer::parseInt)
                .toList();
        Deque<Integer> nums = new ArrayDeque<>(list);
        Deque<TreeNode> nodes = new ArrayDeque<>();
        TreeNode node = new TreeNode(nums.poll());
        nodes.add(node);
        while (!nums.isEmpty()) {
            TreeNode cur = nodes.poll();
            int leftNum = nums.poll();
            if (leftNum != nullNumber) {
                cur.left = new TreeNode(leftNum);
                nodes.add(cur.left);
            }
            if (!nums.isEmpty()) {
                int rightNum = nums.poll();
                if (rightNum != nullNumber) {
                    cur.right = new TreeNode(rightNum);
                    nodes.add(cur.right);
                }
            }
        }
        return node;
    }
}
