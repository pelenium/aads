#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

const int cMagicNumber = 8;

int main() {
  std::cout << std::fixed;

  int n;
  std::cin >> n;

  std::vector<long double> a(n);
  for (int i = 0; i < n; i++) {
    std::cin >> a[i];
  }

  std::vector<long double> pref_log = {0};
  long double current = 0;

  for (int i = 0; i < n; i++) {
    current += std::log(a[i]);
    pref_log.push_back(current);
  }

  int q;
  std::cin >> q;

  for (int i = 0; i < q; i++) {
    int l;
    int r;
    std::cin >> l >> r;

    long double pref_l = pref_log[l];
    long double pref_r = pref_log[r + 1];

    long double answer = std::exp((pref_r - pref_l) / (r - l + 1));

    std::cout << std::setprecision(cMagicNumber) << answer << "\n";
  }
}