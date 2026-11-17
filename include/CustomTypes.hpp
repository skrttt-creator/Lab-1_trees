#ifndef CUSTOM_TYPES_HPP
#define CUSTOM_TYPES_HPP

#include <iostream>
#include <string>
#include <cmath>

struct Complex {
    double re;
    double im;

    Complex(double r = 0.0, double i = 0.0) : re(r), im(i) {}

    double modulusSquared() const {
        return re * re + im * im;
    }

    bool operator==(const Complex& other) const {
        const double eps = 1e-9;
        return std::fabs(re - other.re) < eps && std::fabs(im - other.im) < eps;
    }

    bool operator!=(const Complex& other) const {
        return !(*this == other);
    }

    bool operator<(const Complex& other) const {
        const double eps = 1e-9;
        double m1 = modulusSquared();
        double m2 = other.modulusSquared();
        if (std::fabs(m1 - m2) >= eps) {
            return m1 < m2;
        }
        if (std::fabs(re - other.re) >= eps) {
            return re < other.re;
        }
        return im < other.im - eps;
    }

    bool operator>(const Complex& other) const {
        return other < *this;
    }

    friend std::ostream& operator<<(std::ostream& os, const Complex& c) {
        os << c.re << (c.im >= 0 ? "+" : "") << c.im << "i";
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Complex& c) {
        double r = 0.0, i = 0.0;
        char sign = '+', iChar = 'i';
        if (is >> r >> sign >> i >> iChar) {
            if (sign == '-') i = -i;
            c.re = r;
            c.im = i;
        }
        return is;
    }
};

struct PersonID {
    int series;
    int number;

    PersonID(int s = 0, int n = 0) : series(s), number(n) {}

    bool operator==(const PersonID& other) const {
        return series == other.series && number == other.number;
    }

    bool operator<(const PersonID& other) const {
        if (series != other.series) return series < other.series;
        return number < other.number;
    }
};

class Person {
protected:
    PersonID id;
    std::string firstName;
    std::string lastName;

public:
    Person(PersonID pid = PersonID(), const std::string& fn = "Ivan", const std::string& ln = "Ivanov")
        : id(pid), firstName(fn), lastName(ln) {}

    virtual ~Person() = default;

    PersonID getID() const { return id; }
    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    std::string getFullName() const { return firstName + " " + lastName; }

    bool operator==(const Person& other) const {
        return id == other.id;
    }

    bool operator<(const Person& other) const {
        return id < other.id;
    }

    bool operator>(const Person& other) const {
        return other < *this;
    }
};

class Student : public Person {
private:
    std::string group;

public:
    Student(int series = 0, int number = 0, const std::string& fn = "Student",
            const std::string& ln = "Unknown", const std::string& grp = "B25-517")
        : Person(PersonID(series, number), fn, ln), group(grp) {}

    std::string getGroup() const { return group; }

    friend std::ostream& operator<<(std::ostream& os, const Student& s) {
        os << s.id.series << ":" << s.id.number << ":" << s.firstName << ":" << s.lastName << ":" << s.group;
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Student& s) {
        std::string token;
        if (!(is >> token)) return is;
        std::size_t p1 = token.find(':');
        std::size_t p2 = token.find(':', p1 + 1);
        std::size_t p3 = token.find(':', p2 + 1);
        std::size_t p4 = token.find(':', p3 + 1);
        if (p1 == std::string::npos || p2 == std::string::npos ||
            p3 == std::string::npos || p4 == std::string::npos) {
            is.setstate(std::ios::failbit);
            return is;
        }
        int ser = std::stoi(token.substr(0, p1));
        int num = std::stoi(token.substr(p1 + 1, p2 - p1 - 1));
        std::string fn = token.substr(p2 + 1, p3 - p2 - 1);
        std::string ln = token.substr(p3 + 1, p4 - p3 - 1);
        std::string grp = token.substr(p4 + 1);
        s = Student(ser, num, fn, ln, grp);
        return is;
    }
};

class Teacher : public Person {
private:
    std::string department;

public:
    Teacher(int series = 0, int number = 0, const std::string& fn = "Teacher",
            const std::string& ln = "Unknown", const std::string& dept = "CS")
        : Person(PersonID(series, number), fn, ln), department(dept) {}

    std::string getDepartment() const { return department; }

    friend std::ostream& operator<<(std::ostream& os, const Teacher& t) {
        os << t.id.series << ":" << t.id.number << ":" << t.firstName << ":" << t.lastName << ":" << t.department;
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Teacher& t) {
        std::string token;
        if (!(is >> token)) return is;
        std::size_t p1 = token.find(':');
        std::size_t p2 = token.find(':', p1 + 1);
        std::size_t p3 = token.find(':', p2 + 1);
        std::size_t p4 = token.find(':', p3 + 1);
        if (p1 == std::string::npos || p2 == std::string::npos ||
            p3 == std::string::npos || p4 == std::string::npos) {
            is.setstate(std::ios::failbit);
            return is;
        }
        int ser = std::stoi(token.substr(0, p1));
        int num = std::stoi(token.substr(p1 + 1, p2 - p1 - 1));
        std::string fn = token.substr(p2 + 1, p3 - p2 - 1);
        std::string ln = token.substr(p3 + 1, p4 - p3 - 1);
        std::string dept = token.substr(p4 + 1);
        t = Teacher(ser, num, fn, ln, dept);
        return is;
    }
};

inline int funcInc1(int x) { return x + 1; }
inline int funcInc2(int x) { return x + 2; }
inline int funcDouble(int x) { return x * 2; }
inline int funcSquare(int x) { return x * x; }
inline int funcCube(int x) { return x * x * x; }

struct FuncWrapper {
    using FuncPtr = int(*)(int);
    FuncPtr fn;
    int id;

    FuncWrapper(FuncPtr f = &funcInc1, int identifier = 1) : fn(f), id(identifier) {}

    int evaluate(int x) const {
        return fn ? fn(x) : 0;
    }

    bool operator==(const FuncWrapper& other) const {
        return id == other.id;
    }

    bool operator<(const FuncWrapper& other) const {
        return id < other.id;
    }

    bool operator>(const FuncWrapper& other) const {
        return id > other.id;
    }

    friend std::ostream& operator<<(std::ostream& os, const FuncWrapper& fw) {
        os << "F#" << fw.id << "(2)=" << fw.evaluate(2);
        return os;
    }
};

#endif