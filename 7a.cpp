#include <bits/stdc++.h>
using namespace std;

map<string, pair<int, int>> coords;
map<string, bool> vis;

pair<int, int> dfs(string u, map<string, set<pair<string, pair<int, int>>>> &adj) {
  
  
  vis[u] = 1;

  int dx = 0, dy = 0;
  set<pair<int, int>> avg;

  for(auto &V : adj[u]) {
    string v = V.first;
    dx = V.second.first, dy = V.second.second;
    
    
    if(!vis[v]) {
      auto [x, y] = dfs(v, adj); 
      if(dx == 999 && dy == 999) avg.insert({x, y});
      else {
        coords[u].first = x + dx;
        coords[u].second = y + dy;
       }
    }
  }

  if(coords.find(u) != coords.end()) return coords[u];
  
  if(!avg.empty()) {
    coords[u] = {0, 0};
    for(auto [m,n] : avg) {
        coords[u].first += m;
        coords[u].second += n;
    }

    coords[u].first /= 2;
    coords[u].second /= 2;
  }

  
  return coords[u];
}


int main() {

  map<string, set<pair<string, pair<int, int>>>> adj;
  // 0 -> absolute
  // 1 -> avg
  // 2 -> compute
 
  string s;
  set<string> ok;

  while(cin>>s) {
    ok.insert(s);
    
      string u = ""; int idx, n = s.size();
      for(int i = 0; i < n; i++) {
        if(s[i] != 'i') u += s[i];
        else {
          idx = i;
          break;
        }
      }
      

      if(s[idx+2] == 'a') {
        string x = "", y = "";
        for(int i = idx+4; i < n; i++) {
          if(s[i] != ',') x+=s[i];
          else {
            y = s.substr(i+1);
            break;
          }
        }

        coords[u] = {stoi(x), stoi(y)};
      }

      else if(s[idx+2] == 'b') {
        string nbd1 = "", nbd2 = "";

        for(int i = idx+9; i < n; i++) {
          if(s[i] != 'a') nbd1 += s[i];
          else {
            nbd2 = s.substr(i+3);
            adj[u].insert({nbd1, {999, 999}});
            adj[u].insert({nbd2, {999, 999}});
            break;
          }
        }
      }
      else {
        int comma, f;
        for(int i = idx+2; i < n; i++) {
          if(s[i] == ',') comma = i;
          if(s[i] == 'f') f = i;
        }
        
        bool sign1 = s[idx+2] != '+';
        bool sign2 = s[comma+1] != '+';

        int dx = stoi(s.substr(idx+3, comma-idx-3));
        int dy = stoi(s.substr(comma+2, f-comma-2));

        if(sign1) dx = -dx;
        if(sign2) dy = -dy;

        string v = s.substr(f+4);

        adj[u].insert({v, {dx, dy}});
        adj[v].insert({u, {-dx, -dy}});
      }
  }
 
  dfs("SHOVEL", adj); 

 
  cout<<coords["SHOVEL"].first<<" "<<coords["SHOVEL"].second<<endl;


}


