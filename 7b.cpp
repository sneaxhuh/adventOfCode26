#include <iostream>
#include <map>
#include <set>
#include <Eigen/Dense>
using namespace std;


int main() {

 string s;

 map<string, int> id;
 int cnt = 0, row = 0;
 Eigen::MatrixXd m1 = Eigen::MatrixXd::Zero(797,891);
 Eigen::MatrixXd m2 = Eigen::MatrixXd::Zero(797,891);
 Eigen::VectorXd b1 = Eigen::VectorXd::Zero(797);
 Eigen::VectorXd b2 = Eigen::VectorXd::Zero(797);

//797, 891
 //1328 x 3 matrix
 while(cin>>s) {
      string u = ""; int idx, n = s.size();
      for(int i = 0; i < n; i++) {
        if(s[i] != 'i') u += s[i];
        else {
          idx = i;
          break;
        }
      }
      
       if(id.find(u) == id.end()) {
        id[u] = cnt;
        cnt++;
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

        m1(row, id[u]) = 1;
        b1(row) = stoi(x);
        m2(row, id[u]) = 1;
        b2(row) = stoi(y);

      }

     

      else if(s[idx+2] == 'b') {
        string nbd1 = "", nbd2 = "";

        for(int i = idx+9; i < n; i++) {
          if(s[i] != 'a') nbd1 += s[i];
          else {
            nbd2 = s.substr(i+3);
            if(id.find(nbd1) == id.end()) {
             id[nbd1] = cnt;
             cnt++;
            }

            if(id.find(nbd2) == id.end()) {
             id[nbd2] = cnt;
             cnt++;
             }
            
            m1(row, id[u]) = 2;
            m1(row, id[nbd1]) = -1;
            m1(row, id[nbd2]) = -1;
            m2(row, id[u]) = 2;
            m2(row, id[nbd1]) = -1;
            m2(row, id[nbd2]) = -1; 
            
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

        if(id.find(v) == id.end()) {
        id[v] = cnt;
        cnt++;
        } 

        m1(row, id[u]) = 1;
        m1(row,id[v]) = -1;
        b1(row) = dx;
        
        m2(row, id[u]) = 1;
        m2(row,id[v]) = -1;
        b2(row) = dy;


      }

      row++;

 } 

 //for(auto [x, d] : inv) if(coords.find(x) == coords.end()) id++;
 
  Eigen::VectorXd x = m1.colPivHouseholderQr().solve(b1);
  Eigen::VectorXd y = m2.colPivHouseholderQr().solve(b2);


 cout<<x(id["X"])<<" "<<y(id["X"])<<endl;
 // cout<<coords["SHOVEL"].first<<" "<<coords["SHOVEL"].second<<endl;


}



