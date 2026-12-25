class Solution {
public:
    unordered_map<int, int>rootNode;
    unordered_map<int, int>sizeGraph;

    int findingParent(int node){
        if(node != rootNode[node])
            rootNode[node] = findingParent(rootNode[node]);
        return rootNode[node];
    }
    void unite(int a, int b){
        int rootA = findingParent(a);
        int rootB = findingParent(b);
        if(rootA != rootB){
            if(sizeGraph[rootA] > sizeGraph[rootB]){
                swap(rootA, rootB);
            }
            rootNode[rootB] = rootA;
            sizeGraph[rootA] += sizeGraph[rootB];
            sizeGraph.erase(rootB);
        }
    }        

    int countComponents(int n, vector<vector<int>>& edges) {
        for(int i = 0; i < n; i++){
            rootNode[i] = i;
            sizeGraph[i] = 1; 
        }
        for(int i = 0; i < edges.size(); i++){
            unite(edges[i][0], edges[i][1]);
        }

        return sizeGraph.size();
    }
};