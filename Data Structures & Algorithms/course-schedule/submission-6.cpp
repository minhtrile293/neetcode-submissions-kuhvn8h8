class Solution {
public:
    unordered_map<int, vector<int>> preRe; 
    unordered_map<int, int> visited;

    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        for(int i = 0; i < numCourses; i++){
            preRe[i] = {};
        }
        for(int i = 0; i < prerequisites.size(); i++){
            preRe[prerequisites[i][0]].push_back(prerequisites[i][1]);
        }
        for(int c = 0; c < numCourses; c++){
            if(!dfs(c)){
                return false;
            }
            
        }
        return true;
    }

    bool dfs(int c){
        if(visited.count(c))
            return false;
        visited[c] = 1;
        for(auto pre : preRe[c]){
            if (!dfs(pre))
                return false;
        }
        visited.erase(c);
        preRe[c].clear();
        return true;
    }
};
// 0 => 1
// 1 => {}

// 3 => 2 1
// 2 => 0
// 1 => 0


//     3
// 2       1
//     0
 

