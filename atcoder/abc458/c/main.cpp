#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

auto sol = [](string s) {
	i64 ret = 0;
	for (int i = 0; i < s.size(); i++) {
		if (s[i] != 'C') continue;
		ret += min(i + 1, int(s.size()) - i);
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	string s; cin >> s;
	cout << sol(s) << '\n';
}