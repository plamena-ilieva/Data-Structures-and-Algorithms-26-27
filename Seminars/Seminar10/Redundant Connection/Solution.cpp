class Solution {
private:
    bool dfs(int current,
             int parent,
             const vector<vector<int>>& graph,
             vector<bool>& visited,
             vector<int>& path) {
        visited[current] = true;
        path.push_back(current);

        for (int neighbor : graph[current]) {
            if (neighbor == parent) {
                continue;
            }

            if (visited[neighbor]) {
                auto cycleStart = find(path.begin(), path.end(), neighbor);
                path.erase(path.begin(), cycleStart);
                return true;
            }

            if (dfs(neighbor, current, graph, visited, path)) {
                return true;
            }
        }

        path.pop_back();
        return false;
    }

public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = static_cast<int>(edges.size());
        vector<vector<int>> graph(n + 1);

        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            graph[u].push_back(v);
            graph[v].push_back(u);
        }

        vector<bool> visited(n + 1, false);
        vector<int> path;

        dfs(1, -1, graph, visited, path);

        fill(visited.begin(), visited.end(), false);
        for (int vertex : path) {
            visited[vertex] = true;
        }

        for (int i = n - 1; i >= 0; --i) {
            int u = edges[i][0];
            int v = edges[i][1];

            if (visited[u] && visited[v]) {
                return edges[i];
            }
        }

        return {};
    }
};
