class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        queue<pair<int, int>> q;
        int rows = grid.size();
        int cols = grid[0].size();
        map<pair<int, int>, int>fresh;
    
        for(int i = 0; i < rows; i++){
            for(int j = 0; j < cols; j++){
                if(grid[i][j] == 2){
                    q.push({i, j});
                } else if(grid[i][j] == 1){
                    fresh[{i, j}] = 1;
                }
            }
        }

        int minutes = -1;
        int direction[4][2] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};

        while(!q.empty()){
            minutes++;
            int round = q.size();
            for(int i = 0; i < round; i++){
                auto curr = q.front();
                q.pop();
                for(int d = 0; d < 4; d++){
                    int ir = curr.first + direction[d][0];
                    int jr = curr.second + direction[d][1];
                    if(ir < 0 || jr < 0 || ir >= rows || jr >= cols)
                        continue;
                    if(grid[ir][jr] == 1){
                        grid[ir][jr] = 2;
                        q.push({ir, jr});
                        fresh.erase({ir, jr});
                    }
                }
            }
        }
        if(fresh.size()){
            return -1;
        } else if(minutes == -1)
            return 0;
        

        return minutes;
    }
};
