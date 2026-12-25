package com.example.algorithm;

import java.util.*;

public class CheapestFlightsWithinKStops787_5 {
    public int findCheapestPrice(int n, int[][] flights, int src, int dst, int k) {
        Map<Integer, List<int[]>> map = new HashMap<>();
        for (int[] f : flights) {
            map.putIfAbsent(f[0], new ArrayList<>());
            map.get(f[0]).add(new int[]{f[1], f[2]});
        }
        Queue<int[]> q = new PriorityQueue<>(Comparator.comparingInt(a -> a[1]));
        q.add(new int[]{src, 0, -1});
        Map<Integer, Integer> visitCount = new HashMap<>();
        while (!q.isEmpty()) {
            int[] from = q.poll();
            if (from[0] == dst) return from[1];
            // from[0] 으로 아직 방문한 적이 없어서 큐에 들어있을때 방문 횟수가 더 많은 from[0] 으로의 경로가 큐에 들어 있을 수 있으면
            // 추후에 from[0] 에 최소 비용으로 방문한 정점이 나오고 이후에 from[0] 으로 방문 횟수가 같거나 더 많은 경로가
            // 큐에 계속 쌓여서 불필요한 추가 탐색을 늘어날 수 있어서 이를 제한한다.
            // 여기서 방문 횟수가 같은 경우도 제외하는건 이미 최초 방문 하는 경우가 최소 비용이므로
            // 방문 횟수가 같더라도 이후에 방문 하는건 비용이 더 높기 때문이다
            if (visitCount.containsKey(from[0]) && visitCount.get(from[0]) <= from[2]) continue;
            visitCount.put(from[0], from[2]);
            if (!map.containsKey(from[0])) continue;
            for (int[] to : map.get(from[0])) {
                if (from[2] + 1 == k && to[0] != dst) continue;
                // 아래 코드에 대한 의문이 있었는데 이를 클로드에 질문하고 답변을 얻으면서 의문을 많이 해소했다.
                //
                // (질문)
                // "visitCount 에 해당 원소가 있다는건 결국 해당 원소에 이미 도착했고 최소 비용을 찾았다는 의미예요.
                // 일반적인 다익스트라에서는 이 정점을 다시 방문하지 않도록 합니다.
                // 여기서 방문을 허용하는건 횟수가 더 적기 때문에 현재는 비용이 더 높더라도
                // dst 에 도착했을 때는 최종적으로 비용이 더 작을 가능성이 있어서예요.
                // 그러면 to[0] 로의 방문을 허락하는건 to[0] 을 거쳐서 아직 dst 에 도착한 적이 없어서
                // 1) 큐에 들어있는 상태거나 2) 이미 큐에서 꺼냈거나 3) k 를 초과해서가 맞겠죠?"
                //
                // (답변)
                // 네, 방향은 맞습니다. 다만 세 경우 중 재방문이 실제로 답을 바꾸는 건 "k 초과"뿐입니다.
                // 먼저 확실한 것: dst가 큐에서 나오면 17행에서 바로 return합니다.
                // 그래서 23행이 실행 중이라면 어떤 경로로든 dst가 아직 poll되지 않은 상태입니다.
                // dst가 큐에 들어 있을 수는 있습니다.
                // 말씀하신 세 경우: visitCount는 poll할 때 기록되므로, 값이 있다면 to[0]은 이미 큐에서 꺼낸 상태입니다.
                // 즉 "꺼냈다"는 별도의 경우가 아니라 전제이고, 그 이후가 다음과 같이 나뉩니다.
                //
                // 1. 아직 진행 중: to[0]에서 이어진 다음 상태들이 큐에 남아 있습니다.
                // 2. 중단됨: k 제한에 걸렸거나, 나가는 항공편이 없거나, 뒤쪽 노드에서 22행에 걸렸습니다.
                // to[0]에 두 가지 방식으로 도착했다고 해보겠습니다.
                //  - A: 먼저 도착, 비용 낮음, 경유 많음
                //  - B: 나중 도착, 비용 높음, 경유 적음
                // to[0]에서 dst까지 같은 경로로 간다면 남은 비용이 같으므로 A가 항상 B 이하입니다.
                // 따라서 B가 이기는 건 A는 k 때문에 갈 수 없고 B는 갈 수 있는 경로가 있을 때뿐입니다.
                // "B의 최종 비용이 더 작아질 수 있다"보다는 "A가 못 가는 길을 B는 갈 수 있다"가 더 정확합니다.
                //
                // 즉, 위의 답변을 통해
                // 만약 k 횟수 제한만 없었다면 to[0] 에 최초 방문한 코스가 최종 비용이 적겠지만
                // k 횟수 제한이 있기 때문에 여기에 걸려서 최소 비용으로 갈 수 있는 길을 갈 수 없어서 막힐 수 있기 때문에
                // 더 비싸도 경유가 적은 경로를 허용해줘야 한다는 것을 알 수 있다.
                if (visitCount.containsKey(to[0]) && visitCount.get(to[0]) <= from[2] + 1) continue;
                q.add(new int[]{to[0], from[1] + to[1], from[2] + 1});
            }
        }
        return -1;
    }
}
