#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector c(100'001, 0);
	for (int i = 0; i < n; i++) {
		int x; cin >> x;
		c[x]++;
	}
	for (int i = 1; i <= 100'000; i++) {
		for (int j = 2; i * j <= 100'000; j++) {
			c[i * j] += c[i];
		}
	}
	int q; cin >> q;
	for (int i = 0; i < q; i++) {
		int x; cin >> x;
		cout << c[x] << ' ';
	}
	cout << '\n';
}