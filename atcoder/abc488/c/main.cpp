#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, string s) {
	int ret = 1 << 30;
	int acc = 0;
	int cnt = count(s.begin(), s.end(), '1');
	for (int i = 0; i < n; i++) {
		if (s[i] == '0') acc++;
		if (i >= cnt && s[i - cnt] == '0') acc--;
		if (i >= cnt - 1) ret = min(ret, acc);
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	string s; cin >> s;
	cout << sol(n, s) << '\n';
}
