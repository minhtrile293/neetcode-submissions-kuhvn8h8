class Solution {
public:
    unordered_map<int, int>parents;
    unordered_map<int, int>sizeGraph;
    vector<int>result;
    int findingParent(int a){
        if(a != parents[a]){
            parents[a] = findingParent(parents[a]);
        }
        return parents[a];
    }
    void unite(int a, int b){
        int parentA = findingParent(a);
        int parentB = findingParent(b);
        if(parentA == parentB){
            result.clear();
            result.push_back(a);
            result.push_back(b);
        } else {
            if(sizeGraph[parentA] < sizeGraph[parentA])
                swap(parentA, parentB);
            sizeGraph[parentA] += sizeGraph[parentB];
            parents[parentB] = parentA;
        }
    }

    vector<int> findRedundantConnection(vector<vector<int>>& edges){
        int n = edges.size();
        for(int i = 1; i <= n; i++){
            parents[i] = i;
            sizeGraph[i] = 1;
        }
        for(int i = 0; i < edges.size(); i++){
            unite(edges[i][0], edges[i][1]);
        }
        return result;
    }
};