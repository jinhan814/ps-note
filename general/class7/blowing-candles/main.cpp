#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using f64 = double;

auto sol = [](auto v) {
	auto f = [](auto a, auto b, auto c) {
		int x1 = b[0] - a[0], y1 = b[1] - a[1];
		int x2 = c[0] - b[0], y2 = c[1] - b[1];
		return i64(x1) * y2 - i64(x2) * y1;
	};
	sort(v.begin(), v.end());
	vector a(0, array{ 0, 0 });
	vector b(0, array{ 0, 0 });
	for (auto p : v) {
		while (a.size() >= 2 && f(a[a.size() - 2], a.back(), p) <= 0) a.pop_back();
		while (b.size() >= 2 && f(b[b.size() - 2], b.back(), p) >= 0) b.pop_back();
		a.push_back(p);
		b.push_back(p);
	}
	for (int i = b.size() - 2; i >= 1; i--) {
		a.push_back(b[i]);
	}
	f64 ret = 1e99;
	for (int i = 0, j = 0; i < a.size(); i++) {
		if (j < i + 1) j = i + 1;
		while (j < i + a.size()) {
			i64 v1 = f(a[i], a[(i + 1) % a.size()], a[j % a.size()]);
			i64 v2 = f(a[i], a[(i + 1) % a.size()], a[(j + 1) % a.size()]);
			if (v1 >= v2) break;
			j++;
		}
		int x1 = a[i][1] - a[(i + 1) % a.size()][1];
		int y1 = a[(i + 1) % a.size()][0] - a[i][0];
		int x2 = a[j % a.size()][0] - a[i][0];
		int y2 = a[j % a.size()][1] - a[i][1];
		i64 v1 = i64(x1) * x2 + i64(y1) * y2;
		i64 v2 = i64(x1) * x1 + i64(y1) * y1;
		ret = min(ret, f64(v1) / sqrt(v2));
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, _; cin >> n >> _;
	vector v(n, array{ 0, 0 });
	for (auto& [a, b] : v) cin >> a >> b;
	cout << fixed << setprecision(20);
	cout << sol(v) << '\n';
}