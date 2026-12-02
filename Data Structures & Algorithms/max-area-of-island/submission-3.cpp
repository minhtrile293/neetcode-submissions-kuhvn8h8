class Solution {
public:
    vector<int> parent, size;
    int maxSize = 0;
    int find(int x){
        if(parent[x] != x){
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    bool unite(int x, int y){
        int rootX = find(x);
        int rootY = find(y);
        if(rootX == rootY)
            return false;
        if(size[rootX] > size[rootY])
            swap(rootX, rootY);
        parent[rootX] = rootY;
        size[rootY] += size[rootX];
        if(size[rootY] > maxSize)
            maxSize = size[rootY];
        return true;
    }

    int index(int r, int c, int col){
        return r * col + c;
    }

    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();
        parent.resize(rows * cols + 1);
        size.resize(rows * cols + 1);
        for(int i = 0; i <= rows * cols; i++){
            parent[i] = i;
            size[i] = 1;
        }

        int num = 0;
        vector<pair<int, int>> directions = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};
        for(int i = 0; i < rows; i++){
            for(int j = 0; j < cols; j++){
                if(grid[i][j] == 1){
                    num++;
                    if(!maxSize)
                        maxSize = 1; 
                    for(auto& d : directions){
                        int nr = i + d.first;
                        int nc = j + d.second;
                        if((nr >= 0 && nr < rows) && (nc >= 0 && nc < cols) && grid[nr][nc] == 1){
                            if(unite(index(i, j, cols), index(nr, nc, cols)))
                                num--;
                        }
                    }
                }
            }
        }
        return maxSize;
    }
};
