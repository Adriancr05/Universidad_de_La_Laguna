#include <iostream>

int main() {
  int euros, cents;
  std::cin >> euros >> cents;
  std::cout << "Banknotes of 500 euros: " << euros / 500 << std::endl;
  std::cout << "Banknotes of 200 euros: " << (euros % 500) / 200 << std::endl;
  std::cout << "Banknotes of 100 euros: " << ((euros % 500) % 200) / 100 << std::endl;
  std::cout << "Banknotes of 50 euros: " << (((euros % 500) % 200) % 100) / 50 << std::endl;
  std::cout << "Banknotes of 20 euros: " << ((((euros % 500) % 200) % 100) % 50) / 20 << std::endl;
  std::cout << "Banknotes of 10 euros: " << (((((euros % 500) % 200) % 100) % 50) % 20) / 10 << std::endl;
  std::cout << "Banknotes of 5 euros: " << ((((((euros % 500) % 200) % 100) % 50) % 20) % 10) / 5 << std::endl;
  std::cout << "Coins of 2 euros: " << (((((((euros % 500) % 200) % 100) % 50) % 20) % 10) % 5) / 2 << std::endl;
  std::cout << "Coins of 1 euro: " << (((((((euros % 500) % 200) % 100) % 50) % 20) % 10) % 5) % 2 << std::endl;
  std::cout << "Coins of 50 cents: " << cents / 50 << std::endl;
  std::cout << "Coins of 20 cents: " << (cents % 50) / 20 << std::endl;
  std::cout << "Coins of 10 cents: " << ((cents % 50) % 20) / 10 << std::endl;
  std::cout << "Coins of 5 cents: " << (((cents % 50) % 20) % 10) / 5 << std::endl;
  std::cout << "Coins of 2 cents: " << ((((cents % 50) % 20) % 10) % 5) / 2 << std::endl;
  std::cout << "Coins of 1 cent: " << ((((cents % 50) % 20) % 10) % 5) % 2 << std::endl;
  return 0;
}
