#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, auto v) {
	vector d(n, vector(n, -1)); d[0][0] = 1;
	vector q(1, pair(0, 0));
	while (q.size()) {
		vector nq(0, pair(0, 0));
		for (auto [x, y] : q) {
			for (int i = 0; i < 4; i++) {
				int nx = x + "1012"[i] - '1';
				int ny = y + "2101"[i] - '1';
				if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
				if ((x + y) % 2 == 0 && v[x][y] <= v[nx][ny]) continue;
				if ((x + y) % 2 == 1 && v[x][y] >= v[nx][ny]) continue;
				if (d[nx][ny] != -1) continue;
				d[nx][ny] = d[x][y] + 1;
				nq.push_back(pair(nx, ny));
			}
		}
		q.swap(nq);
	}
	return d[n - 1][n - 1];
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector v(n, vector(n, 0));
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) cin >> v[i][j];
	}
	cout << sol(n, v) << '\n';
}
