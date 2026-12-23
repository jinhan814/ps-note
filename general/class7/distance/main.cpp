#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, auto v) {
	auto calc1 = [](auto v) {
		auto ccw = [](auto a, auto b, auto c) {
			int x1 = b[0] - a[0], y1 = b[1] - a[1];
			int x2 = c[0] - b[0], y2 = c[1] - b[1];
			int res = x1 * y2 - x2 * y1;
			return res ? res > 0 ? 1 : -1 : 0;
		};
		sort(v.begin(), v.end());
		vector a(0, array{ 0, 0 });
		vector b(0, array{ 0, 0 });
		for (auto p : v) {
			while (a.size() >= 2 && ccw(a[a.size() - 2], a.back(), p) <= 0) a.pop_back();
			while (b.size() >= 2 && ccw(b[b.size() - 2], b.back(), p) >= 0) b.pop_back();
			a.push_back(p);
			b.push_back(p);
		}
		for (int i = b.size() - 2; i >= 1; i--) {
			a.push_back(b[i]);
		}
		int ret = 0;
		for (int i = 0, j = 0; i < a.size(); i++) {
			if (j < i + 1) j = i + 1;
			while (j < i + a.size()) {
				int x1 = a[(i + 1) % a.size()][0] - a[i][0];
				int y1 = a[(i + 1) % a.size()][1] - a[i][1];
				int x2 = a[(j + 1) % a.size()][0] - a[j % a.size()][0];
				int y2 = a[(j + 1) % a.size()][1] - a[j % a.size()][1];
				if (x1 * y2 - x2 * y1 <= 0) break;
				j++;
			}
			int dx = a[i][0] - a[j % a.size()][0];
			int dy = a[i][1] - a[j % a.size()][1];
			ret = max(ret, dx * dx + dy * dy);
		}
		return ret;
	};
	auto calc2 = [](auto v) {
		sort(v.begin(), v.end(), [&](auto a, auto b) { return a[1] < b[1]; });
		int ret = 1 << 30;
		set s{ v[0] };
		for (int i = 1, j = 0; i < v.size(); i++) {
			if (ret == 0) break;
			while (j < i) {
				int d = (v[i][1] - v[j][1]) * (v[i][1] - v[j][1]);
				if (d < ret) break;
				s.erase(v[j++]);
			}
			int x = sqrt(ret) + 1;
			if ((x - 1) * (x - 1) >= ret) x--;
			auto lo = s.lower_bound({ v[i][0] - x + 1, -(1 << 30) });
			auto hi = s.upper_bound({ v[i][0] + x - 1, 1 << 30 });
			while (lo != hi) {
				int dx = v[i][0] - (*lo)[0];
				int dy = v[i][1] - (*lo)[1];
				ret = min(ret, dx * dx + dy * dy);
				lo++;
			}
			s.insert(v[i]);
		}
		return ret;
	};
	auto calc3 = [](auto v) {
		int mn1 = 1 << 30, mx1 = -(1 << 30);
		int mn2 = 1 << 30, mx2 = -(1 << 30);
		for (auto [a, b] : v) {
			mn1 = min(mn1, a + b);
			mx1 = max(mx1, a + b);
			mn2 = min(mn2, a - b);
			mx2 = max(mx2, a - b);
		}
		return max(mx1 - mn1, mx2 - mn2);
	};
	auto calc4 = [](auto v) {
		sort(v.begin(), v.end(), [&](auto a, auto b) { return a[1] < b[1]; });
		int ret = 1 << 30;
		set s{ v[0] };
		for (int i = 1, j = 0; i < v.size(); i++) {
			if (ret == 0) break;
			while (j < i && v[i][1] - v[j][1] >= ret) s.erase(v[j++]);
			auto lo = s.lower_bound({ v[i][0] - ret + 1, -(1 << 30) });
			auto hi = s.upper_bound({ v[i][0] + ret - 1, 1 << 30 });
			while (lo != hi) {
				int dx = v[i][0] - (*lo)[0];
				int dy = v[i][1] - (*lo)[1];
				ret = min(ret, abs(dx) + abs(dy));
				lo++;
			}
			s.insert(v[i]);
		}
		return ret;
	};
	vector ret(6, 0);
	ret[0] = calc1(v);
	ret[1] = calc2(v);
	ret[2] = calc3(v);
	ret[3] = calc4(v);
	for (int i = 0; i < n; i++) {
		auto [a, b] = v[i];
		v[i][0] = a + b;
		v[i][1] = a - b;
	}
	ret[4] = calc3(v) / 2;
	ret[5] = calc4(v) / 2;
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector v(n, array{ 0, 0 });
	for (auto& [a, b] : v) cin >> a >> b;
	auto res = sol(n, v);
	for (int i = 0; i < 6; i++) cout << res[i] << '\n';
}