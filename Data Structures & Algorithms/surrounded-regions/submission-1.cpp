class Solution {
public:

    int direction[4][2] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};
    void dfs(vector<vector<char>>& board, vector<vector<int>>& mapped, int i, int j){
        int m = board.size();
        int n = board[0].size();
        for(int k = 0; k < 4; k++){
            int ir = i + direction[k][0];
            int jr = j + direction[k][1];
            if(ir < 0 || jr < 0 || ir >= m || jr >= n){
                continue;
            }
            if(board[ir][jr] == 'O' && mapped[ir][jr] == 0){
                mapped[ir][jr] = 1;
                dfs(board, mapped, ir, jr);
            }
        }
    }
    void solve(vector<vector<char>>& board) {
        int rows = board.size();
        int cols = board[0].size();
        
        vector<vector<int>>mapped;
        mapped.resize(rows, vector<int>(cols, 0));
        for(int j = 0; j < cols; j++){
            if(board[0][j] == 'O'){
                mapped[0][j] = 1;
                dfs(board, mapped, 0, j);
            }
            if(board[rows - 1][j] == 'O'){
                mapped[rows - 1][j] = 1;
                dfs(board, mapped, rows - 1, j);
            }
        }

        for(int i = 1; i < rows - 1; i++){
            if(board[i][0] == 'O'){
                mapped[i][0] = 1;
                dfs(board, mapped, i, 0);
            }
            if(board[i][cols - 1] == 'O'){
                mapped[i][cols - 1] = 1;
                dfs(board, mapped, i, cols - 1);
            }
        }

        for(int i = 1; i < rows - 1; i++){
            for(int j = 1; j < cols - 1; j++){
                if(board[i][j] == 'O' && mapped[i][j] == 0){
                    board[i][j] = 'X';
                }
            }
        }
    }
};

