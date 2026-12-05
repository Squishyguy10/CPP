#include <bits/stdc++.h> 
using namespace std;
        
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string a, b;
    cin >> a >> b;

    string s = a + "$" + b;
    int failure[s.length()];
    failure[0] = 0;
    int j = 1;
    int l = 0;
    while(j < s.length()) {
        if(s[j] == s[l]) {
            l++;
            failure[j] = l;
            j++;
        }
        else if(l > 0) {
            l = failure[l-1];
        }
        else {
            failure[j] = 0;
            j++;
        }
    }

    cout << a + b.substr(failure[s.length()-1]);

    return 0;
}