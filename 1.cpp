#include <bits/stdc++.h>
using namespace std;

int main()
{
    map<int, int> freq;
    vector<pair<int, int>> cnt;

    int x;

    while(cin>>x) {
        freq[x]++;
    }

    for(auto &[elmnt, f] : freq) cnt.push_back({f, elmnt});

    sort(cnt.begin(), cnt.end());

    cout<<cnt[0].second * cnt[1].second * cnt[2].second<<endl;
}
