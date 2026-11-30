#include <map>
#include <cmath>
#include <stack>
#include <cctype>
#include <sstream>
#include <algorithm>
#include <functional>

#include "calculator.h"

bool isFuncChar(char c) {
  return isalpha((unsigned char)c);
}

int prec(const std::string& op) {
  if (op == "+" || op == "-") return 1;
  if (op == "*" || op == "/" || op == "%") return 2;
  if (op == "^") return 3;
  return 0;
}

bool isRightAssoc(const std::string& op) {
  return op == "^";
}

std::vector<Token> tokenize(const std::string& s) {
  std::vector<Token> out;
  size_t i = 0;
  while (i < s.size()) {
    char c = s[i];
    if (isspace((unsigned char)c)) {
      ++i;
      continue;
    }
    if ((c >= '0' && c <= '9') || ( c== '.')) {
      size_t j = i;
      while (j < s.size() && (isdigit((unsigned char)s[j]) || s[j] == '.')) ++j;
      Token t;
      t.type = NUMBER;
      t.text = s.substr(i, j - i);
      t.value = std::stod(t.text);
      out.push_back(t);
      i = j;
      continue;
    }
    if (isFuncChar(c)) {
      size_t j = i;
      while (j < s.size() && (isFuncChar(s[j]) || isdigit((unsigned char)s[j]))) ++j;
      Token t;
      t.type = FUNC;
      t.text = s.substr(i,j-i);
      out.push_back(t);
      i = j;
      continue;
    }
    if (c == '+' || c == '-' || c== '*' || c == '/' || c == '^' || c == '%') {
      Token t;
      t.type = OP;
      t.text = std::string(1, c);
      out.push_back(t);
      ++i;
      continue;
    }
    if (c == '(') {
      Token t;
      t.type = LPAREN;
      t.text = "(";
      out.push_back(t);
      ++i;
      continue;
    }
    if (c == ')') {
      Token t;
      t.type = RPAREN;
      t.text = ")";
      out.push_back(t);
      ++i;
      continue;
    }
    if (c == ',') {
      Token t;
      t.type = COMMA;
      t.text = ",";
      out.push_back(t);
      ++i;
      continue;
    } else throw CalcError(std::string("Invalid character in expression: ") + c);
  }
  std::vector<Token> fixed;
  for (size_t k = 0; k < out.size(); ++k) {
    if (out[k].type == OP && out[k].text == "-") {
      if (k==0 || out[k-1].type == OP || out[k - 1].type == LPAREN || out[k - 1].type == COMMA) {
        Token tnum;
        tnum.type = NUMBER;
        tnum.text = "0";
        tnum.value = 0.0;
        fixed.push_back(tnum);
      }
    }
    fixed.push_back(out[k]);
  }
  return fixed;
}

std::vector<Token> shuntingYard(const std::vector<Token>& tokens) {
  std::vector<Token> output;
  std::stack<Token> ops;
  // Number of arguments of each function call that is still open
  std::stack<int> argCounts;
  for (size_t i = 0; i < tokens.size(); ++i) {
    Token tk = tokens[i];
    if (tk.type == NUMBER) output.push_back(tk);
    else if (tk.type == FUNC) {
      if (i + 1 >= tokens.size() || tokens[i + 1].type != LPAREN) {
        throw CalcError("Function " + tk.text + " must be followed by '('");
      }
      ops.push(tk);
      // An empty call such as f() has no arguments
      bool empty = i + 2 < tokens.size() && tokens[i + 2].type == RPAREN;
      argCounts.push(empty ? 0 : 1);
    }
    else if (tk.type == COMMA) {
      while (!ops.empty() && ops.top().type != LPAREN) {
        output.push_back(ops.top());
        ops.pop();
      }
      if (ops.empty() || argCounts.empty()) throw CalcError("Misplaced comma or mismatched parentheses");
      ++argCounts.top();
    } else if (tk.type == OP){
      while (!ops.empty() && ops.top().type == OP){
        std::string a = ops.top().text;
        if ((!isRightAssoc(tk.text) && prec(tk.text) <= prec(a)) || (isRightAssoc(tk.text) && prec(tk.text) < prec(a))) {
          output.push_back(ops.top());
          ops.pop();
        } else break;
      }
      ops.push(tk);
    } else if (tk.type == LPAREN) ops.push(tk);
    else if (tk.type == RPAREN) {
      while (!ops.empty() && ops.top().type != LPAREN) {
        output.push_back(ops.top());
        ops.pop();
      }
      if (ops.empty()) throw CalcError("Mismatched parentheses");
      ops.pop();
      if (!ops.empty() && ops.top().type == FUNC) {
        Token func = ops.top();
        ops.pop();
        func.argc = argCounts.top();
        argCounts.pop();
        output.push_back(func);
      }
    }
  }
  while (!ops.empty()){
    if (ops.top().type != OP) throw CalcError("Mismatched parentheses");
    output.push_back(ops.top());
    ops.pop();
  }
  return output;
}

double applyFunc(const std::string& name, const std::vector<double>& args) {
  if (name == "sin") { if(args.size() != 1) throw CalcError("sin() takes 1 argument"); return sin(args[0]); }
  if (name == "cos") { if(args.size() != 1) throw CalcError("cos() takes 1 argument"); return cos(args[0]); }
  if (name == "tan") { if(args.size() != 1) throw CalcError("tan() takes 1 argument"); return tan(args[0]); }
  if (name == "asin") { if(args.size() != 1) throw CalcError("asin() takes 1 argument"); return asin(args[0]); }
  if (name == "acos") { if(args.size() != 1) throw CalcError("acos() takes 1 argument"); return acos(args[0]); }
  if (name == "atan") { if(args.size() != 1) throw CalcError("atan() takes 1 argument"); return atan(args[0]); }
  if (name == "sqrt") { if(args.size() != 1) throw CalcError("sqrt() takes 1 argument"); if(args[0] < 0) throw CalcError("sqrt() domain error"); return sqrt(args[0]); }
  if (name == "log") { if(args.size() == 1) { if(args[0] <= 0 ) throw CalcError("log() domain error"); return log10(args[0]); } if(args.size() == 2) { if(args[0] <= 0 || args[1] <= 0) throw CalcError("log() domain error"); return log(args[1]) / log(args[0]); } throw CalcError("log() takes 1 or 2 arguments"); }
  if (name == "ln") { if(args.size() != 1) throw CalcError("ln() takes 1 argument"); if(args[0] <= 0) throw CalcError("ln() domain error"); return log(args[0]); }
  if (name == "exp") { if(args.size() != 1) throw CalcError("exp() takes 1 argument"); return exp(args[0]); }
  if (name == "pow") { if(args.size() != 2) throw CalcError("pow() takes 2 arguments"); return pow(args[0], args[1]); }
  if (name == "abs") { if(args.size() != 1) throw CalcError("abs() takes 1 argument"); return fabs(args[0]); }
  if (name == "max") { if(args.size() < 1) throw CalcError("max() needs >=1 argument"); double m = args[0]; for(size_t i = 1; i < args.size(); ++i) if(args[i] > m) m = args[i]; return m; }
  if (name == "min") { if(args.size() < 1) throw CalcError("min() needs >=1 argument"); double m = args[0]; for(size_t i = 1; i < args.size(); ++i) if(args[i] < m) m = args[i]; return m; }
  throw CalcError("Unknown function: " + name);
}

double applyOp(const std::string& op, double a, double b) {
  if(op == "+") return a + b;
  if(op == "-") return a - b;
  if(op == "*") return a * b;
  if(op == "/") { if(b == 0) throw CalcError("Division by zero"); return a / b; }
  if(op == "%") { if(b == 0) throw CalcError("Modulo by zero"); return fmod(a, b); }
  if(op == "^") return pow(a,b);
  throw CalcError("Unknown operator: " + op);
}

double evaluateRPN(const std::vector<Token>& rpn) {
  std::stack<double> st;
  for (auto tk : rpn){
    if (tk.type == NUMBER) st.push(tk.value);
    else if (tk.type == OP) {
      if (st.size() < 2) throw CalcError("Insufficient operands for operator");
      double b = st.top(); st.pop();
      double a = st.top(); st.pop();
      st.push(applyOp(tk.text, a, b));
    } else if (tk.type == FUNC) {
      // Take exactly the arguments of this call, so the rest of the
      // expression stays on the stack: 1 + max(2, 3) → 1 + 3
      if (st.size() < static_cast<size_t>(tk.argc)) {
        throw CalcError("Insufficient arguments for function " + tk.text);
      }
      std::vector<double> args(tk.argc);
      for (int k = tk.argc - 1; k >= 0; --k) {
        args[k] = st.top();
        st.pop();
      }
      st.push(applyFunc(tk.text, args));
    }
  }
  if(st.size() != 1) throw CalcError("Malformed expression");
  return st.top();
}

double Calculator::evaluate(const std::string& expr) const {
  std::vector<Token> toks = tokenize(expr);
  std::vector<Token> rpn = shuntingYard(toks);
  return evaluateRPN(rpn);
}