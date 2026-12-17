class Solution {
public:
    vector<int> shortestAlternatingPaths(
        int n,
        vector<vector<int>>& redEdges,
        vector<vector<int>>& blueEdges
    ) {
        vector<vector<int>> redGraph(n);
        vector<vector<int>> blueGraph(n);

        for (const auto& edge : redEdges) {
            redGraph[edge[0]].push_back(edge[1]);
        }
        for (const auto& edge : blueEdges) {
            blueGraph[edge[0]].push_back(edge[1]);
        }

        vector<bool> visitedRed(n, false);
        vector<bool> visitedBlue(n, false);
        vector<int> result(n, -1);

        queue<pair<int, char>> q;
        q.push({0, '#'});
        int steps = 0;

        while (!q.empty()) {
            int levelSize = q.size();

            for (int i = 0; i < levelSize; ++i) {
                auto [current, previousColor] = q.front();
                q.pop();

                if (result[current] == -1) {
                    result[current] = steps;
                }

                if (previousColor == 'r' || previousColor == '#') {
                    for (int neighbor : blueGraph[current]) {
                        if (!visitedBlue[neighbor]) {
                            visitedBlue[neighbor] = true;
                            q.push({neighbor, 'b'});
                        }
                    }
                }

                if (previousColor == 'b' || previousColor == '#') {
                    for (int neighbor : redGraph[current]) {
                        if (!visitedRed[neighbor]) {
                            visitedRed[neighbor] = true;
                            q.push({neighbor, 'r'});
                        }
                    }
                }
            }

            ++steps;
        }

        return result;
    }
};
