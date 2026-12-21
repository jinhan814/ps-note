#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, int q, auto a, auto b, auto qs) {
	sort(a.begin(), a.end());
	sort(b.begin(), b.end());
	auto calc = [&](int l, int r) {
		int v1 = upper_bound(b.begin(), b.end(), l) - b.begin();
		int v2 = a.end() - lower_bound(a.begin(), a.end(), r);
		return v1 + v2;
	};
	vector ret(q, 0);
	for (int i = 0; i < q; i++) {
		auto [l, r] = qs[i];
		ret[i] = calc(l, r);
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, q; cin >> n >> q;
	vector a(n, 0), b(n, 0);
	vector qs(q, array{ 0, 0 });
	for (int i = 0; i < n; i++) cin >> a[i] >> b[i];
	for (int i = 0; i < q; i++) cin >> qs[i][0] >> qs[i][1];
	auto res = sol(n, q, a, b, qs);
	for (int i = 0; i < q; i++) cout << res[i] << '\n';
}
