#include "fibonacci_calculator.h"

long long fibonacci_calculator::calculate(int number) {

    if (number <= 1) return number;

    long long first = 0;
    long long second = 1;
    for (int index = 2; index <= number; index++) {
        long long temporary = first + second;
        first = second;
        second = temporary;
    }
    return second;
}