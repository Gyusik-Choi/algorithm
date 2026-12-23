package com.example;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.stream.Collectors;

public class ConstructBinaryTreeFromPreorderAndInorderTraversal105_4 {
    public TreeNode buildTree(int[] preorder, int[] inorder) {
        return build(
                Arrays.stream(preorder).boxed().collect(Collectors.toCollection(ArrayList::new)),
                Arrays.stream(inorder).boxed().collect(Collectors.toCollection(ArrayList::new)));
    }

    private TreeNode build(List<Integer> preorder, List<Integer> inorder) {
        if (preorder.isEmpty()) return null;
        Integer val = preorder.getFirst();
        TreeNode node = new TreeNode(val);
        int inIdx = inorder.indexOf(val);
        List<Integer> inLeft = inorder.subList(0, inIdx);
        List<Integer> preLeft = preorder.subList(1, 1 + inLeft.size());
        List<Integer> inRight = inorder.subList(inIdx + 1, inorder.size());
        List<Integer> preRight = preorder.subList(1 + inLeft.size(), preorder.size());
        node.left = build(preLeft, inLeft);
        node.right = build(preRight, inRight);
        return node;
    }
}
