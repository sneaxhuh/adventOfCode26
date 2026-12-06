#include <bits/stdc++.h>
using namespace std;

int main() {

    int n;
    cin >> n;

    vector<vector<char>> grid(n, vector<char>(n));
    vector<pair<int,int>> points;
    int ans = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            points.push_back({i, j});
        }
    }

    for (int i = 0; i < n*n; i++) {
        for (int j = i+1; j < n*n; j++) {

            int r1 = points[i].first, r2 = points[j].first;
            int c1 = points[i].second, c2 = points[j].second;

            if(grid[r1][c1] != '#' || grid[r2][c2] != '#') continue;

            int b = r2-r1, l = c2-c1; 
            if(l > 0 && c2+b < n && r1-l >= 0 && grid[r1-l][c1+b] == '#' && grid[r2-l][c2+b] == '#') ans++;
            
           
        }
    }

    cout << ans << endl;
}

