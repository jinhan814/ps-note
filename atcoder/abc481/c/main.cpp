#include <bits/stdc++.h>
using namespace std;

auto sol = [](int q, auto qs) {
	vector ret(q, 0);
	map c{ pair(string{}, 0) };
	for (int i = 0; i < q; i++) {
		if (c.count(qs[i]) == 0) c[qs[i]] = c.size();
		ret[i] = c[qs[i]];
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int q; cin >> q;
	vector qs(q, string{});
	for (int i = 0; i < q; i++) cin >> qs[i];
	auto res = sol(q, qs);
	for (int x : res) cout << x << '\n';
}