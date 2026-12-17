class Solution {
public:
    unordered_map<int, vector<int>> subNode;
    vector<int> statePath;
    vector<int> connected;
    

    bool validTree(int n, vector<vector<int>>& edges) {
        int numGraph = n;
        statePath.resize(n, 0);
        connected.resize(n);
        for(int i = 0; i < n; i++){
            subNode[i] = {};
            connected[i] = i;
        }

        for(auto edge : edges){
            subNode[edge[0]].push_back(edge[1]);
            subNode[edge[1]].push_back(edge[0]);
        }
        
        for(int i = 0; i < n; i++){
            if(!dfs(i, i, i)){
                return false;
            }
        }
        int root = connected[0];
        for(int i = 0; i < n; i++){
            if(connected[i] != root)
                return false;
            cout << i << " " << connected[i] << endl;
        }

        return true;
    }

    bool dfs(int node, int root, int preNode){
        if(statePath[node] == 2)
            return true;
        if(statePath[node] == 1)
            return false;
        
        statePath[node] = 1;
        for(auto nextNode : subNode[node]){
            if(nextNode == preNode)
                continue;
            if(statePath[nextNode] == 2){
                connected[node] = connected[nextNode];
                root = connected[node];
                continue;
            }   
            if(!dfs(nextNode, root, node)){
                return false;
            }
        }

        statePath[node] = 2;
        connected[node] = root;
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
