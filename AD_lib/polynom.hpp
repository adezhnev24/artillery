#pragma once

#include <vector>
#include <cmath>
#include "exceptions.hpp"


class Polynomial {
private:
    double* coeffs;
    size_t sz;

    bool is_zero(double x) const {
        return (std::abs(x - 0.0) < 1e-9);
    }

    bool equal(double x, double y) const {
        return (std::abs(x - y) < 1e-9);
    }

    void normalize() {
        size_t i = sz-1;
        while (is_zero(coeffs[i]) && i != 0) {
            sz--; i--;
        }
    }

public:
    Polynomial(): coeffs(new double[1]{0.0}), sz(1) {}

    Polynomial(const double* arr, int size): coeffs(nullptr), sz(1) {
        if (size<=0) throw Invalid_Argument("Number of coefficients must be a natural number!");
        coeffs = new double[size];
        for (int i = 0; i < size; i++) {
            coeffs[i] = arr[i];
        }
        sz = size;
        normalize();
    }

    Polynomial(const std::vector<double> &init): coeffs(nullptr), sz(1) {
        if (init.size()<=0) throw Invalid_Argument("Number of coefficients must be a natural number!");
        sz = init.size();
        coeffs = new double[init.size()];
        for (size_t i = 0; i < init.size(); i++) {
            coeffs[i] = init[i];
        }
        normalize();
    }

    Polynomial(const Polynomial &other): coeffs(new double[other.sz]), sz(other.sz) {
        for (size_t i = 0; i < other.sz; i++) {
            coeffs[i] = other.coeffs[i];
        }
    }

    Polynomial& operator=(const Polynomial &other) {
        if (this != &other) {
            double *new_coeffs = new double[other.sz];
            for (size_t i = 0; i < other.sz; i++) {
                new_coeffs[i] = other.coeffs[i];
            }
            delete[] coeffs;
            coeffs = new_coeffs;
            sz = other.sz;
        }
        return *this;
    };

    ~Polynomial() {delete[] coeffs;}

    int degree() const {
        if (sz==1 && is_zero(coeffs[0])) throw Domain_Error("Degree is undefined for a zero polynomial P(x) = 0");
        else return static_cast<int>(sz-1);
    }

    double value(double x) const {
        if (sz==1 && is_zero(coeffs[0])) return 0.0;
        double res = coeffs[sz-1];
        for (size_t i = sz-1; i-- > 0; ) { res = res*x + coeffs[i]; }
        return res;
    }

    Polynomial& derivative() {
        if (sz <= 1) {
            coeffs[0] = 0.0;
            sz = 1;
            return *this;
        }

        size_t new_sz = sz-1;
        double *new_coeffs = new double[new_sz];

        for (size_t i=1; i<sz;i++) {
            new_coeffs[i-1] = i*coeffs[i];
        }

        delete[] coeffs;
        sz = new_sz;
        coeffs = new_coeffs;

        normalize();
        return *this;
    }

    Polynomial& integrate(double C=0.0) {
        if (sz == 1 && is_zero(coeffs[0])) {
            coeffs[0] = C;
            return *this;
        }

        size_t new_sz = sz+1;
        double *new_coeffs = new double[new_sz];
        new_coeffs[0] = C;

        for (size_t i=0; i<sz;i++) {
            new_coeffs[i+1] = coeffs[i]/(i+1);
        }

        delete[] coeffs;
        sz = new_sz;
        coeffs = new_coeffs;

        normalize();
        return *this;
    }

    double integral(double a, double b) const {
        if (equal(a,b)) return 0.0;
        Polynomial tmp(*this);
        tmp.integrate();
        return tmp.value(b) - tmp.value(a);
    }

    Polynomial operator++(int) const {
        Polynomial tmp(*this);
        tmp.integrate();
        return tmp;
    }

    Polynomial operator--(int) const {
        Polynomial tmp(*this);
        tmp.derivative();
        return tmp;
    }

    double operator()(double x) const {
        return value(x);
    }

    double operator[](int i) const {
        if (i < 0 || static_cast<size_t>(i) >= sz) throw Invalid_Argument("There is no coefficients with such degree!");
        return coeffs[i];
    }

    Polynomial& operator+=(const Polynomial &other) {
        size_t new_sz = (sz > other.sz) ? sz : other.sz;
        double* new_coeffs = new double[new_sz];
        for (size_t i = 0; i < new_sz; ++i) {
            double a = (i < sz) ? coeffs[i] : 0.0;
            double b = (i < other.sz) ? other.coeffs[i] : 0.0;
            new_coeffs[i] = a + b;
        }
        delete[] coeffs;
        coeffs = new_coeffs;
        sz = new_sz;
        normalize();
        return *this;
    }

    Polynomial& operator-=(const Polynomial &other) {
        size_t new_sz = (sz > other.sz) ? sz : other.sz;
        double* new_coeffs = new double[new_sz];
        for (size_t i = 0; i < new_sz; ++i) {
            double a = (i < sz) ? coeffs[i] : 0.0;
            double b = (i < other.sz) ? other.coeffs[i] : 0.0;
            new_coeffs[i] = a - b;
        }
        delete[] coeffs;
        coeffs = new_coeffs;
        sz = new_sz;
        normalize();
        return *this;
    }

    friend Polynomial operator+(const Polynomial& p1, const Polynomial& p2) {
        Polynomial result(p1);
        result += p2;
        return result;
    }

    friend Polynomial operator-(const Polynomial& p1, const Polynomial& p2) {
        Polynomial result(p1);
        result -= p2;
        return result;
    }
};