class Solution {
public:
    int direction[4][2] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {

        int m = heights.size();
        int n = heights[0].size();

        vector<vector<int>>res;
        vector<vector<int>>visited;
        visited.resize(m, (vector<int>(n, 0)));

        queue<pair<int, int>>q;
        // Pacific
        for(int j = 0; j < n; j++){
            q.push({0, j});
            visited[0][j] = 1;
        }
        for(int i = 1; i < m; i++){
            q.push({i, 0});
            visited[i][0] = 1;
        }
        while(!q.empty()){
            auto curr = q.front();
            q.pop();
            for(int k = 0; k < 4; k++){
                int ir = curr.first + direction[k][0];
                int jr = curr.second + direction[k][1];
                if(ir < 0 || ir >= m || jr < 0 || jr >= n)
                    continue;
                if(visited[ir][jr] == 0){
                    if(heights[ir][jr] >= heights[curr.first][curr.second]){
                        q.push({ir, jr});
                        visited[ir][jr] = 1;
                    }
                }
            }
        }

        //Atlantic
        for(int i = 0; i < m; i++){
            if(visited[i][n - 1] == 1)
                res.push_back({i, n - 1});
            visited[i][n - 1] = 2;
            q.push({i, n - 1});
        }

        for(int j = 0; j < n; j++){
            if(visited[m - 1][j] == 1){
                res.push_back({m - 1, j});
            }
                
            visited[m - 1][j] = 2;
            q.push({m - 1, j});
        }

        while(!q.empty()){
            auto curr = q.front();
            q.pop();
            for(int k = 0; k < 4; k++){
                int ir = curr.first + direction[k][0];
                int jr = curr.second + direction[k][1];
                if(ir < 0 || ir >= m || jr < 0 || jr >= n || visited[ir][jr] == 2)
                    continue;
                if(heights[ir][jr] >= heights[curr.first][curr.second]){
                    if(visited[ir][jr] == 1){
                        res.push_back({ir, jr});
                    }
                    q.push({ir, jr});
                    visited[ir][jr] = 2;
                }
            }
        }
        return res;
    }
};

