#include <bits/stdc++.h>
using namespace std;

auto sol = [](int q, auto qs) {
	priority_queue<int, vector<int>, greater<>> pq;
	vector ret(q, 0);
	for (int i = 0; i < q; i++) {
		auto [op, x] = qs[i];
		if (op == 1) {
			pq.push(x);
		}
		else {
			while (pq.size() && pq.top() <= x) {
				pq.pop();
			}
		}
		ret[i] = pq.size();
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int q; cin >> q;
	vector qs(q, array{ 0, 0 });
	for (int i = 0; i < q; i++) cin >> qs[i][0] >> qs[i][1];
	auto res = sol(q, qs);
	for (int x : res) cout << x << '\n';
}