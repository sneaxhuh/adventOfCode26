#include <bits/stdc++.h>
using namespace std;

int main() {

  string s; 
  int ans = 0;
  while(cin>>s) {
      int n = s.size();
      int best = INT_MAX;  
      for(int win_size = 1; win_size <= n; win_size++) {
          bool poss = true;
          string ref = s;
          for(int j = 0; j < n-win_size; j++) {
              if(ref[j] == '?') continue;
              if(ref[j+win_size] != '?' && ref[j] != ref[j+win_size]) {
                  poss = false;
                  break;
              }
              ref[j+win_size] = ref[j];
          }

          if(poss) best = min(best, win_size);
      }

      ans += best;
        
    }

  cout<<ans<<endl;
  }


