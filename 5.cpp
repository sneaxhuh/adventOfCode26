#include <bits/stdc++.h>
using namespace std;

vector<vector<bool>> dp(10000, vector<bool>(10000, false));


void recurse(long long num, int prev, map<long long, int> &reach, vector<string> &ops) {
  
  if(num > 9999) return;

  if(dp[num][prev] || dp[prev][num]) return;

  for(int idx = 0; idx < 9; idx++) {
    long long curr = num;
    if(ops[idx] == "[4]") {
      curr *= 10;
      curr += 4;
    }
    else if(ops[idx] == "[*9]") {
      curr *= 9;
    }

    else if(ops[idx] == "[6]") {
      curr *= 10;
      curr += 6;
    }

    else if(ops[idx] == "[/2]") {
        curr /= 2;
    }

    else if(ops[idx] == "[1->9]") {
      long long nnum = 0, i = 1;
      while(curr) {
        int unit = curr%10;
        if(unit == 1) unit = 9;
        nnum = unit * i + nnum;
        i *= 10;
        curr /= 10;
      }

      curr = nnum;
    }


    else if(ops[idx] == "[*7]") {
      curr *= 7;
    }

    else if(ops[idx] == "[0->9]") {
      long long nnum = 0, i = 1;

      if(curr == 0) curr = 9;
      else {
      while(curr) {
        int unit = curr%10;
        if(unit == 0) unit = 9;
        nnum = unit * i + nnum;
        i *= 10;
        curr /= 10;
      }
        
        curr = nnum;
      }
    }

    else if(ops[idx] == "[oct]") {
      
      long long nnum = 0, i = 1;

      while(curr) {
        nnum += (curr%8 * i);
        i *= 10;
        curr /= 8;
      }

      curr = nnum;
      
    }

    else if(ops[idx] == "[bksp]") {
      curr /= 10;
    }

    dp[num][prev] = 1;
    recurse(curr, num, reach, ops);

  }

  reach[num] = 1;

}


  int main() {
    //dp[new][old]
    string s;
    vector<string> ops;

    while(cin>>s) ops.push_back(s);
    

    map<long long, int> reach; 
    reach[0] = 1;
 

    recurse(0, 0, reach, ops);
    long long ans = 0;
    for(auto &[val, r] : reach) if(r==1) ans += val;
    cout<<ans<<endl;

  }

