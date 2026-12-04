class Solution {
public:
    int dir[4][2] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};
    void islandsAndTreasure(vector<vector<int>>& grid) {

        queue<pair<int, int>>q;
        for(int i = 0; i < grid.size(); i++){
            for(int j = 0; j < grid[0].size(); j++){
                if(grid[i][j] == 0){
                    int path = 0;
                    q.push({i, j});

                    while(!q.empty()){     
                        int items = q.size();
                        for(int tmp = 0; tmp < items; tmp++){
                            auto t = q.front();
                            q.pop();

                            for(int k = 0; k < 4; k++){
                                int idx = t.first + dir[k][0];
                                int jdx = t.second + dir[k][1];
                                if(idx < 0 || jdx < 0 || idx >= grid.size() || jdx >= grid[0].size() || grid[idx][jdx] == -1 || grid[idx][jdx] == 0){
                                    continue;
                                }
                                if(path + 1 >= grid[idx][jdx])
                                    continue;
                                grid[idx][jdx] = path + 1;
                                q.push({idx, jdx});
                            }
                        }
                        path++;
                    }

                }
            }
        }

    }
};


// [3,-1,0,2]
// [2,3,1,-1]
// [1,-1,4,-1]
// [0,-1,6,9]

