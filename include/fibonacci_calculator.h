#ifndef fibonacci_calculator_h
#define fibonacci_calculator_h

#include <string>

class fibonacci_calculator {
public:
    static long long calculate(int number);
    static std::string get_function_name() { return "fibonacci"; }
};

#endif