#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	string s; cin >> s;
	for (char c : s) {
		if (c == 'A') cout << "Alpha ";
		if (c == 'B') cout << "Bravo ";
		if (c == 'C') cout << "Charlie ";
	}
	cout << '\n';
}
