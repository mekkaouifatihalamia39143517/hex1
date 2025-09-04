// hex_game_hw4.cpp
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// -------------------
// Disjoint Set Union (Union-Find)
// -------------------
class DSU {
    vector<int> parent, rank;
public:
    DSU(int n) {
        parent.resize(n);
        rank.assign(n, 0);
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return;
        if (rank[ra] < rank[rb]) parent[ra] = rb;
        else if (rank[ra] > rank[rb]) parent[rb] = ra;
        else {
            parent[rb] = ra;
            rank[ra]++;
        }
    }
};

// -------------------
// Helpers
// -------------------
inline int indexCell(int row, int col, int n) {
    return row * n + col;
}

vector<pair<int,int>> neighbors(int row, int col, int n) {
    vector<pair<int,int>> result;
    int dr[6] = {-1,-1,0,0,1,1};
    int dc[6] = {0,1,-1,1,-1,0};
    for (int k=0;k<6;k++) {
        int r = row+dr[k], c = col+dc[k];
        if (r>=0 && r<n && c>=0 && c<n) result.push_back(make_pair(r,c));
    }
    return result;
}

// -------------------
// HexBoard class
// -------------------
class HexBoard {
    int n;
    vector<vector<char>> board;
    DSU dsu;
    int leftB, rightB, topR, bottomR;

public:
    HexBoard(int size=11) : n(size), board(size, vector<char>(size, '.')), dsu(size*size+4) {
        leftB = n*n;
        rightB = n*n+1;
        topR = n*n+2;
        bottomR = n*n+3;
    }

    void printBoard() {
        for (int r=0;r<n;r++) {
            cout << string(r,' ');
            for (int c=0;c<n;c++) {
                cout << board[r][c];
                if (c!=n-1) cout << ' ';
            }
            cout << "\n";
        }
    }

    bool isLegal(int row,int col) {
        return row>=0 && row<n && col>=0 && col<n && board[row][col]=='.';
    }

    bool applyMove(int row,int col,char color) {
        color = toupper(color);
        if (color!='B' && color!='R') {
            cerr << "Color must be 'B' or 'R'\n";
            return false;
        }
        if (!isLegal(row,col)) return false;
        board[row][col] = color;
        int idx = indexCell(row,col,n);

        if (color=='B') {
            if (col==0) dsu.unite(idx,leftB);
            if (col==n-1) dsu.unite(idx,rightB);
        } else {
            if (row==0) dsu.unite(idx,topR);
            if (row==n-1) dsu.unite(idx,bottomR);
        }

        vector<pair<int,int>> neigh = neighbors(row,col,n);
        for (size_t i=0;i<neigh.size();i++) {
            int r2 = neigh[i].first;
            int c2 = neigh[i].second;
            if (board[r2][c2]==color) {
                dsu.unite(idx,indexCell(r2,c2,n));
            }
        }
        return true;
    }

    char winner() {
        if (dsu.find(leftB)==dsu.find(rightB)) return 'B';
        if (dsu.find(topR)==dsu.find(bottomR)) return 'R';
        return '.';
    }
};

// -------------------
// Auto test
// -------------------
void autoTest() {
    HexBoard b(5);
    // Sequence of moves leading to Blue win
    int moves[9][3] = {
        {0,0,'B'},{0,1,'R'},
        {1,0,'B'},{1,1,'R'},
        {2,0,'B'},{2,1,'R'},
        {3,0,'B'},{3,1,'R'},
        {4,0,'B'}
    };
    for (int i=0;i<9;i++) {
        b.applyMove(moves[i][0],moves[i][1],(char)moves[i][2]);
    }
    b.printBoard();
    cout << "Winner detected: " << b.winner() << "\n";
}

// -------------------
// Demo play
// -------------------
void demoPlay() {
    cout << "Demo: 7x7 board, interactive play. Blue (B) starts first.\n";
    HexBoard board(7);
    char current = 'B';
    while (true) {
        board.printBoard();
        char w = board.winner();
        if (w=='B' || w=='R') {
            cout << "Winner: " << w << "\n";
            break;
        }
        cout << "Move " << current << " (row col) or q to quit: ";
        string s;
        cin >> s;
        if (s=="q" || s=="Q") break;
        int r,c;
        try {
            r = stoi(s);
            cin >> c;
        } catch (...) {
            cout << "Invalid input, please enter row col\n";
            continue;
        }
        if (!board.isLegal(r,c)) {
            cout << "Illegal move!\n";
            continue;
        }
        board.applyMove(r,c,current);
        current = (current=='B')?'R':'B';
    }
}

// -------------------
// Main
// -------------------
int main() {
    cout << "Running automatic test...\n";
    autoTest();
    cout << "\nNow interactive demo.\n";
    demoPlay();
    return 0;
}
