#include <bits/stdc++.h>
using namespace std;

auto sol = [](string a, string b, string c) {
	if (c[0] != a[0] && c[0] != a[1]) return false;
	if (c[1] != b[0] && c[1] != b[1]) return false;
	return true;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	string a, b, c; cin >> a >> b >> c;
	cout << (sol(a, b, c) ? "Yes" : "No") << '\n';
}
