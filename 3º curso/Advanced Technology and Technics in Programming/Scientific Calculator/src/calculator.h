#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <string>
#include <vector>
#include <stdexcept>

enum TokenType {
  NUMBER,
  OP,
  FUNC,
  LPAREN,
  RPAREN,
  COMMA
};

struct Token {
  TokenType type;
  std::string text;
  double value;
  int argc = 0;  // Number of arguments (only for FUNC tokens)
};

bool isFuncChar(char c);
int prec(const std::string& op);
bool isRightAssoc(const std::string& op);
std::vector<Token> tokenize(const std::string& s);
std::vector<Token> shuntingYard(const std::vector<Token>& tokens);
double applyFunc(const std::string& name, const std::vector<double>& args);
double applyOp(const std::string& op, double a, double b);
double evaluateRPN(const std::vector<Token>& rpn);

class CalcError : public std::runtime_error {
 public:
  explicit CalcError(const std::string &msg) : std::runtime_error(msg) {}
};

class Calculator {
 public:
  double evaluate(const std::string& expr) const;
};

#endif // CALCULATOR_H
