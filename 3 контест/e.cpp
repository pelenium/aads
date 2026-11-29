#include <deque>
#include <iostream>
#include <string>

int main() {
  int n;
  std::cin >> n;

  std::deque<int> l;
  std::deque<int> r;

  for (int i = 0; i < n; i++) {
    std::string s;
    std::cin >> s;

    if (s == "+") {
      int x;
      std::cin >> x;
      r.push_back(x);
    } else if (s == "*") {
      int x;
      std::cin >> x;
      l.push_back(x);
    } else if (s == "-") {
      std::cout << l.front() << '\n';
      l.pop_front();
    }

    if (l.size() < r.size()) {
      l.push_back(r.front());
      r.pop_front();
    } else if (l.size() > r.size() + 1) {
      r.push_front(l.back());
      l.pop_back();
    }
  }
}