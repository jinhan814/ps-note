#include <bits/stdc++.h>
using namespace std;

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	int acc = 0;
	for (int i = 0; i < n; i++) {
		int x; cin >> x;
		acc ^= x;
	}
	cout << (acc ? "koosaga" : "cubelover") << '\n';
}