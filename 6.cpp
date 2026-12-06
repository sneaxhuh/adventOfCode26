#include <bits/stdc++.h>
using namespace std;

int main() {
  
  map<int, set<int>> adj;
  map<int, bool> vis;
  string s;
  //queue<int> q;

  while(cin>>s) {
    string idstr = ""; int u, idx;
    for(int i = 0; i < s.size(); i++) {
        if(s[i] == '-') {
            u = stoi(idstr);
            idx = i;
            break;
        }
        else {
            idstr += s[i];
        }
    }

    idstr = "";

    for(int i = idx+1; i < s.size(); i++) {
        if(s[i] == ',') {
            adj[u].insert(stoi(idstr));
            adj[stoi(idstr)].insert(u);
            idstr = "";
        }
        else {
            idstr += s[i];
        }
    }

    adj[u].insert(stoi(idstr));
    adj[stoi(idstr)].insert(u);
  }

  /*
  for(auto &[u, nbd] : adj) if(nbd.size()== 2) {
    cout<<u<<" ";
    q.push(u);
    vis[u] = 1;
  }

  int ans;
  while(!q.empty()) {
    int u = q.front(); q.pop();

    ans = u;

    for(auto &v : adj[u]) {
      if(!vis[v]) {
        q.push(v);
        vis[v] = 1;
      }
    }
  }

  cout<<ans<<endl;
  */ 

 
  queue<pair<int, int>> q; map<int, int> dist;
  q.push({2026, 0});
  vis[2026] = 1;

  while(!q.empty()) {
      int u = q.front().first, d = q.front().second;
      dist[u] = d;
      q.pop();

      for(auto &v : adj[u]) {
        if(!vis[v]) {
            q.push({v, d+1});
            vis[v] = 1;
        }
      }
  }

  cout<<dist[1]<<" "<<dist[2]<<" "<<dist[3]<<endl;
  //cout<<dist[312]<<" "<<dist[1106]<<" "<<dist[1318]<<" "<<dist[1674]<<endl;

  
  for(auto &v : adj[1]) cout<<v<<" "<<dist[v]<<" new ";
  cout<<'\n';
  for(auto &v : adj[2]) cout<<v<<" "<<dist[v]<<" new ";
  cout<<'\n';
  for(auto &v : adj[3]) cout<<v<<" "<<dist[v]<<" new ";
  cout<<'\n';



}
