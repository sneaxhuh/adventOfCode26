#include <bits/stdc++.h>
using namespace std;

int main() {

  string s; cin>>s;

  map<char, int> dist;
  dist['r'] = 0, dist['o'] = 1, dist['y'] = 2, dist['g'] = 3, dist['b'] = 4, dist['v'] = 5;
  int ans = 0, pos = 0;

  map<char, int> freq;

  for(auto &c : s) freq[c]++;

  string tr = "";

  for(int i = 0 ; i < freq['r']; i++) tr += 'r';
  for(int i = 0 ; i < freq['v']; i++) tr += 'v';
  for(int i = 0 ; i < freq['b']; i++) tr += 'b';
  for(int i = 0 ; i < freq['g']; i++) tr += 'g';
  for(int i = 0 ; i < freq['y']; i++) tr += 'y';
  for(int i = 0 ; i < freq['o']; i++) tr += 'o';

  for(auto &c : tr) {

      if(pos < dist[c]) ans += dist[c] - pos;
      else ans += 6 - pos + dist[c];


      pos = dist[c];
      //cout<<pos<<" "<<ans<<endl;

  }

  //groovyyoyo
  //rvooooyyyg
  //rvybog
  //rvbgyo

  cout<<ans<<endl;
}
