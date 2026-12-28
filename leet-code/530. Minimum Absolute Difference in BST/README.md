# LeetCode

## [530. Minimum Absolute Difference in BST](https://leetcode.com/problems/minimum-absolute-difference-in-bst/)

### Java

#### MinimumAbsoluteDifferenceInBST530

[LeetCode - Minimum Height Trees](https://leetcode.com/problems/minimum-height-trees/description/) 와 동일한 문제다.

재귀와 중위 순회를 활용해서 풀이했다.

이진 탐색 트리가 입력으로 주어지기 때문에 오른쪽 자식 노드, 부모 노드, 왼쪽 자식 노드 순서로 탐색하면 이전에 방문한 노드가 현재 노드보다 항상 값이 크다.

이전에 방문한 노드의 값과 최소 거리 차이를 별도 변수로 두고 현재 값과 비교하면서 갱신해나갔다.

<br>

#### MinimumAbsoluteDifferenceInBST530_2

중위 순회를 활용하되 MinimumAbsoluteDifferenceInBST530 와 달리 재귀가 아닌 반복 구조로 풀이했다.

반복 구조로 중위 순회를 구현하기 위해 이중으로 while 문을 두었다. 바깥의 while 문은 스택이 비어있지 않거나 노드가 null 이 아니면 반복한다. 안쪽의 while 문은 노드가 null 이 아니면 반복한다.

안쪽의 while 문이 노드가 null 이 돼서 종료되더라도 스택에 노드가 남아있으면 바깥의 while 문이 종료되지 않아서 탐색을 이어나갈 수 있다.

중위 순회를 하기 위해 안쪽 while 문에서는 node 를 오른쪽으로 이동해가면서 스택에 노드를 추가한다. 그리고 노드가 null 이 되어 안쪽 while 문이 종료되면 스택에서 노드를 꺼내어 최소 거리 차이를 비교하고 이전 값을 현재 값으로 갱신한 뒤에 노드를 왼쪽 노드로 갱신한다.

<br>

#### MinimumAbsoluteDifferenceInBST530_4

모리스 순회 방식을 적용해서 풀이했다. 모리스 순회는 재귀, 반복 방식과 달리 공간 복잡도를 O(1)로 풀이할 수 있다는 장점이 있다.

트리 순회는 보통 재귀나 반복 구조를 사용하는데 재귀의 경우 호출 스택이 쌓이고 반복 구조는 스택 공간을 사용한다. 모리스 순회는 기본적으로는 반복 구조를 사용하지만 스택을 사용하지 않는다. 대신 트리를 변경하기 때문에 스레드 안전성이 보장되지 않는 환경에서는 주의해야 한다. 일반적인 알고리즘 문제 풀이에서는 스레드 안전성이 큰 관계가 없기 때문에 무방하다고 볼 수 있다.

모리스 순회 관련 검색을 하다가 [이 게시글](https://www.reddit.com/r/leetcode/comments/120skvg/how_often_asked_morris_traversal_during_interviews/?tl=ko)을 보게 됐고, 모리스 순회를 응용한 [이 문제](https://leetcode.com/problems/flatten-binary-tree-to-linked-list/description/)도 함께 풀이해보면 좋을 듯 해서 별도로 풀이를 진행했다.

<br>

<참고>

자바 알고리즘 인터뷰

https://kr.linkedin.com/posts/siddharth2006_gfg160-day85-geeksforgeeks-activity-7383886732582113280-r5jA?tl=ko

https://jerry-log.pages.dev/posts/CS/Algorithms/Morris%20Traversal/

https://www.reddit.com/r/leetcode/comments/120skvg/how_often_asked_morris_traversal_during_interviews/?tl=ko

https://leetcode.com/problems/flatten-binary-tree-to-linked-list/description/

