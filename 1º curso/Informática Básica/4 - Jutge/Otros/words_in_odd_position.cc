#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int main() {
  std::string word;
  std::vector<std::string> vector_words;
  while (std::cin >> word && word != ".") {
    vector_words.push_back(word);
  }
  for (int i {1}; i < vector_words.size(); i++) {
    vector_words.erase(vector_words.begin() + i);
  }
  std::reverse(vector_words.begin(), vector_words.end());
  for (const std::string& component: vector_words) {
    std::cout << component << std::endl;
  }
  return 0;
}
