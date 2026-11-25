#ifndef COMPUTEINT_H
#define COMPUTEINT_H

class ComputeInt {
 public:
  ComputeInt() : number_(0) {}
  ComputeInt(const int number) : number_(number) {}
  int Factorial() const;
  int SumSerie() const;
  bool IsPrime() const;
  bool IsPerfectPrime();
  bool AreRelativePrimes(int number) const;
 private:
  int number_;
  std::vector<int> SplitDigits() const;
  int GreatestCommonDivisor(int number) const;
};

#endif
