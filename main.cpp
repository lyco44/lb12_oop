#include <array>
#include <cstddef>
#include <iostream>

class PolynomPow2 {
    std::array<double, 3> coefficients;

public:
    PolynomPow2(double x2 = 0, double x1 = 0, double x0 = 0)
        : coefficients{x0, x1, x2} {}
    ~PolynomPow2() = default;

    double getCoefficient(std::size_t power) const {
        return coefficients.at(power);
    }

    void setCoefficient(std::size_t power, double value) {
        coefficients.at(power) = value;
    }

    PolynomPow2 operator+(const PolynomPow2& other) const {
        return PolynomPow2(coefficients[2] + other.coefficients[2],
                           coefficients[1] + other.coefficients[1],
                           coefficients[0] + other.coefficients[0]);
    }

    PolynomPow2 operator-(const PolynomPow2& other) const {
        return PolynomPow2(coefficients[2] - other.coefficients[2],
                           coefficients[1] - other.coefficients[1],
                           coefficients[0] - other.coefficients[0]);
    }

    PolynomPow2 operator*(double number) const {
        return PolynomPow2(coefficients[2] * number,
                           coefficients[1] * number,
                           coefficients[0] * number);
    }

    void print() const {
        std::cout << getCoefficient(2) << "x^2";
        for (int power = 1; power >= 0; --power) {
            const double value = getCoefficient(power);
            std::cout << (value < 0 ? " - " : " + ")
                      << (value < 0 ? -value : value)
                      << (power == 1 ? "x" : "");
        }
        std::cout << '\n';
    }
};

int main() {
    PolynomPow2 p(2, 0, 4);
    p.setCoefficient(1, -3);
    const PolynomPow2 q(-1, 5, -2);

    std::cout << "P(x) = ";
    p.print();
    std::cout << "Q(x) = ";
    q.print();
    std::cout << "P + Q = ";
    (p + q).print();
    std::cout << "P - Q = ";
    (p - q).print();
    std::cout << "P * 2 = ";
    (p * 2).print();
}
