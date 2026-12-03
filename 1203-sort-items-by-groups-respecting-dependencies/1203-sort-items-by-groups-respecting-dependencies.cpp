class Solution {
public:
    // Kahn's Algorithm: BFS-based Topological Sort
    vector<int> kahn(int V, vector<vector<int>> &adj)
    {
        vector<int> res;

        vector<int> indegree(V, 0);

        // Calculate indegree of every node
        for(int i = 0; i < V; i++)
        {
            for(auto &id : adj[i])
            {
                indegree[id]++;
            }
        }

        queue<int> q;

        // Initially push all nodes having indegree 0
        for(int i = 0; i < V; i++)
        {
            if(indegree[i] == 0)
                q.push(i);
        }

        while(!q.empty())
        {
            int u = q.front();
            res.push_back(u);
            q.pop();

            for(int &v : adj[u])
            {
                indegree[v]--;

                if(indegree[v] == 0)
                    q.push(v);
            }
        }

        return res;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {

        // Step 1: Assign unique groups to ungrouped items
        int totalGroups = m;

        for(int i = 0; i < n; i++)
        {
            if(group[i] == -1)
                group[i] = totalGroups++;
        }

        // Step 2: Create two separate graphs
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(totalGroups);

        for(int i = 0; i < n; i++)
        {
            for(int prev : beforeItems[i])
            {
                if(group[i] == group[prev])
                {
                    // Same group: dependency between items
                    itemGraph[prev].push_back(i);
                }
                else
                {
                    // Different groups: dependency between groups
                    groupGraph[group[prev]].push_back(group[i]);
                }
            }
        }

        // Step 3: Topologically sort groups
        vector<int> groupOrder = kahn(totalGroups, groupGraph);

        if(totalGroups != groupOrder.size())
            return {};

        // Step 4: Topologically sort individual items
        vector<int> itemOrder = kahn(n, itemGraph);

        if(n != itemOrder.size())
            return {};

        // Step 5: Collect topologically sorted items by group
        vector<vector<int>> itemsByGroup(totalGroups);

        for(int i = 0; i < n; i++)
        {
            itemsByGroup[group[itemOrder[i]]].push_back(itemOrder[i]);
        }

        // Step 6: Construct answer using group ordering
        vector<int> res(n);

        int x = 0;

        for(int i = 0; i < totalGroups; i++)
        {
            for(auto &e : itemsByGroup[groupOrder[i]])
            {
                res[x++] = e;
            }
        }

        return res;
    }
};