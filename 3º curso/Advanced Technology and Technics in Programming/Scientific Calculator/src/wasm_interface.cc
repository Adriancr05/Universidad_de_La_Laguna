#include <string>
#include <sstream>

#include "calculator.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

Calculator calc;

extern "C" {
  EMSCRIPTEN_KEEPALIVE
  const char* evaluate_expression(const char* expr) {
    static std::string last;
    Calculator calc;
    try {
      double v = calc.evaluate(std::string(expr));
      std::ostringstream oss;
      oss.setf(std::ios::fixed);
      oss.precision(10);
      oss << v;
      last = oss.str();
      return last.c_str();
    } catch(const CalcError& e) {
      last = std::string("Error: ") + e.what();
      return last.c_str();
    } catch(const std::exception &e) {
      last = std::string("Error: ") + e.what();
      return last.c_str();
    }
  }
}