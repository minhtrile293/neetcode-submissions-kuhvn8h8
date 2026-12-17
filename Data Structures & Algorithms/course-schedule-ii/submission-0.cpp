class Solution {
public:
    unordered_map<int, vector<int>> preRe;
    unordered_map<int, int> visiting;
    unordered_map<int, int> visited;
    bool checkCycle = false;


    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<int> orders;
        
        for(int i = 0; i < numCourses; i++){
            preRe[i] = {};
        }
        for(int i = 0; i < prerequisites.size(); i++){
            preRe[prerequisites[i][0]].push_back(prerequisites[i][1]);
        }
        
        for(int c = 0; c < numCourses; c++){
            dfs(orders, c);
        }

        if(checkCycle)
            orders.clear();

        return orders;
    }

    void dfs(vector<int>& orders, int c){
        if(visiting.count(c)){
            checkCycle = true;
            return;
        }
        if(visited.count(c))
            return;
        visiting[c] = 1;
        for(auto pre : preRe[c]){
            dfs(orders, pre);
        }
        visited[c] = 1;
        visiting.clear();
        preRe[c].clear();

        orders.push_back(c);
    }
};
// 0 => 
// 2 1 0 

// 0 => 1
// 1 => 2
// 2 => 0

// 0 => {}
// 1 => 0
// 2 => {}

// 0 1

// 0 => 1 2
// 1 => {}
// 2 => 1 3
// 3 => 1
// 4 => 5 0
// 5 => 0 2

// 1 3 2 0 5 4


// 4
// 5
//     0
//         2
// 1              3

        
//     0   1   2

// 0 1
// 2 3
// 0 2
// 5 2
// 4 5
// 5 0
// 4 0
// 2 1

// 5 3 1 2 0 4


// 3 2 1 0

