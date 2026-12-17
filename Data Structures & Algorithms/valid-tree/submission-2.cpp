class Solution {
public:
    vector<vector<int>> subNode;
    vector<bool> visited;
    int visitedNode = 0;
    
    bool validTree(int n, vector<vector<int>>& edges) {
        subNode.resize(n);
        visited.resize(n, false);

        for(auto edge : edges){
            subNode[edge[0]].push_back(edge[1]);
            subNode[edge[1]].push_back(edge[0]);
        }
        
        if(!dfs(0, -1)){
            return false;
        }
        return visitedNode == n;
    }

    bool dfs(int node, int preNode){
        if(visited[node])
            return false;

        visited[node] = true;
        visitedNode++;
        for(auto nextNode : subNode[node]){
            if(nextNode == preNode)
                continue;
            if(!dfs(nextNode, node)){
                return false;
            }
        }
        return true;
    }
};

// 0 => 1 => 2 => 3 

// 0 = 1
// 1 = 2, 3, 4
// 2 = 3



// 0 = 1 2 3
// 1 = 4

// 0 = 1, 2
// 3 = 0
// 1 = 4
