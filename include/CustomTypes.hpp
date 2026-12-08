#pragma once

#include <cmath>
#include <iostream>
#include <string>

struct Complex {
    double re;
    double im;

    static constexpr double eps = 1e-9;

    Complex(double r = 0.0, double i = 0.0) : re(r), im(i) {}

    double modulusSquared() const {
        return re * re + im * im;
    }

    bool operator<(const Complex& other) const {
        double m1 = modulusSquared();
        double m2 = other.modulusSquared();
        if (std::fabs(m1 - m2) > eps) {
            return m1 < m2;
        }
        if (std::fabs(re - other.re) > eps) {
            return re < other.re;
        }
        if (std::fabs(im - other.im) > eps) {
            return im < other.im;
        }
        return false;
    }

    bool operator==(const Complex& other) const {
        return std::fabs(re - other.re) <= eps && std::fabs(im - other.im) <= eps;
    }

    bool operator!=(const Complex& other) const {
        return !(*this == other);
    }
};

inline std::ostream& operator<<(std::ostream& os, const Complex& c) {
    os << c.re << ' ' << c.im;
    return os;
}

inline std::istream& operator>>(std::istream& is, Complex& c) {
    is >> c.re >> c.im;
    return is;
}

struct PersonID {
    int series;
    int number;

    PersonID(int s = 0, int n = 0) : series(s), number(n) {}

    bool operator<(const PersonID& other) const {
        if (series != other.series) {
            return series < other.series;
        }
        return number < other.number;
    }

    bool operator==(const PersonID& other) const {
        return series == other.series && number == other.number;
    }

    bool operator!=(const PersonID& other) const {
        return !(*this == other);
    }
};

inline std::ostream& operator<<(std::ostream& os, const PersonID& id) {
    os << id.series << ' ' << id.number;
    return os;
}

inline std::istream& operator>>(std::istream& is, PersonID& id) {
    is >> id.series >> id.number;
    return is;
}

struct Student {
    std::string firstName;
    std::string lastName;
    std::string group;

    Student() = default;

    Student(std::string first, std::string last, std::string grp)
        : firstName(std::move(first)), lastName(std::move(last)), group(std::move(grp)) {}

    bool operator==(const Student& other) const {
        return firstName == other.firstName &&
               lastName == other.lastName &&
               group == other.group;
    }

    bool operator!=(const Student& other) const {
        return !(*this == other);
    }
};

inline std::ostream& operator<<(std::ostream& os, const Student& s) {
    os << s.firstName << ' ' << s.lastName << ' ' << s.group;
    return os;
}

inline std::istream& operator>>(std::istream& is, Student& s) {
    is >> s.firstName >> s.lastName >> s.group;
    return is;
}

struct Teacher {
    std::string firstName;
    std::string lastName;
    std::string department;

    Teacher() = default;

    Teacher(std::string first, std::string last, std::string dep)
        : firstName(std::move(first)), lastName(std::move(last)), department(std::move(dep)) {}

    bool operator==(const Teacher& other) const {
        return firstName == other.firstName &&
               lastName == other.lastName &&
               department == other.department;
    }

    bool operator!=(const Teacher& other) const {
        return !(*this == other);
    }
};

inline std::ostream& operator<<(std::ostream& os, const Teacher& t) {
    os << t.firstName << ' ' << t.lastName << ' ' << t.department;
    return os;
}

inline std::istream& operator>>(std::istream& is, Teacher& t) {
    is >> t.firstName >> t.lastName >> t.department;
    return is;
}

using MathFunc = double (*)(double);