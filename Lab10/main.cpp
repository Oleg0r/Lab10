#include <iostream>
#include <cmath>
#include <string>
using namespace std;

class Triangle {
protected:
    double a, b, c;

public:
    Triangle(double side1, double side2, double side3)
        : a(side1), b(side2), c(side3) {
        if (!isValidTriangle()) {
            cout << "Попередження: Некоректні сторони трикутника!" << endl;
        }
    }

    bool isValidTriangle() const {
        return (a + b > c) && (a + c > b) && (b + c > a) &&
            (a > 0) && (b > 0) && (c > 0);
    }

    double perimeter() const {
        return a + b + c;
    }

    double area() const {
        double s = perimeter() / 2.0;
        return sqrt(s * (s - a) * (s - b) * (s - c));
    }

    virtual void displayInfo() const = 0;

    virtual ~Triangle() {}

    double getA() const { return a; }
    double getB() const { return b; }
    double getC() const { return c; }
};

class RightTriangle : public Triangle {
public:
    RightTriangle(double cathetus1, double cathetus2)
        : Triangle(cathetus1, cathetus2, sqrt(cathetus1* cathetus1 + cathetus2 * cathetus2)) {
        cout << "Створено прямокутний трикутник (катети: "
            << cathetus1 << ", " << cathetus2 << ")" << endl;
    }

    RightTriangle(double side1, double side2, double side3)
        : Triangle(side1, side2, side3) {
        cout << "Створено прямокутний трикутник (сторони: "
            << side1 << ", " << side2 << ", " << side3 << ")" << endl;
    }

    double medianToHypotenuse() const {
        double hypotenuse = max(max(a, b), c);
        return hypotenuse / 2.0;
    }

    void displayInfo() const override {
        cout << "\n=== Прямокутний трикутник ===" << endl;
        cout << "Сторони: a=" << a << ", b=" << b << ", c=" << c << endl;
        cout << "Периметр: " << perimeter() << endl;
        cout << "Площа: " << area() << endl;
        cout << "Медіана до гіпотенузи: " << medianToHypotenuse() << endl;
    }
};

class ParallelRightTriangle : public RightTriangle {
private:
    double middleLineLength;

public:
    ParallelRightTriangle(double cathetus1, double cathetus2)
        : RightTriangle(cathetus1, cathetus2) {
        double hypotenuse = sqrt(cathetus1 * cathetus1 + cathetus2 * cathetus2);
        middleLineLength = hypotenuse / 2.0;
        cout << "Додано властивість паралельності до середньої лінії" << endl;
    }

    double getMiddleLineLength() const {
        return middleLineLength;
    }

    void displayInfo() const override {
        cout << "\n=== Прямокутний трикутник з паралельною середньою лінією ===" << endl;
        cout << "Сторони: a=" << a << ", b=" << b << ", c=" << c << endl;
        cout << "Периметр: " << perimeter() << endl;
        cout << "Площа: " << area() << endl;
        cout << "Медіана до гіпотенузи: " << medianToHypotenuse() << endl;
        cout << "Довжина середньої лінії (паралельної гіпотенузі): "
            << middleLineLength << endl;
    }
};

int main() {
    setlocale(LC_ALL, "uk_UA");
    cout << "=== Лабораторна робота №10: Поліморфізм C++ ===" << endl;
    cout << "=== Ієрархія класів трикутників ===\n" << endl;

    cout << "1. Створення прямокутного трикутника за катетами 3 і 4:" << endl;
    RightTriangle rt1(3.0, 4.0);
    rt1.displayInfo();

    cout << "\n\n2. Створення прямокутного трикутника за трьома сторонами 5, 12, 13:" << endl;
    RightTriangle rt2(5.0, 12.0, 13.0);
    rt2.displayInfo();

    cout << "\n\n3. Створення прямокутного трикутника з паралельною середньою лінією:" << endl;
    ParallelRightTriangle prt(6.0, 8.0);
    prt.displayInfo();

    cout << "\n\n=== Демонстрація поліморфізму через вказівники ===" << endl;

    Triangle* triangles[3];
    triangles[0] = new RightTriangle(3.0, 4.0);
    triangles[1] = new RightTriangle(5.0, 12.0, 13.0);
    triangles[2] = new ParallelRightTriangle(8.0, 15.0);

    cout << "\nВиклик displayInfo() через базовий вказівник:" << endl;
    for (int i = 0; i < 3; i++) {
        triangles[i]->displayInfo();
    }

    cout << "\n\n=== Обчислення радіусів кіл ===" << endl;
    RightTriangle testTriangle(3.0, 4.0);

    double S = testTriangle.area();
    double p = testTriangle.perimeter() / 2.0;

    double r_inscribed = S / p;

    double hypotenuse = max(max(testTriangle.getA(), testTriangle.getB()),
        testTriangle.getC());
    double r_circumscribed = hypotenuse / 2.0;

    cout << "Для трикутника зі сторонами 3, 4, 5:" << endl;
    cout << "Радіус вписаного кола: " << r_inscribed << endl;
    cout << "Радіус описаного кола: " << r_circumscribed << endl;

    for (int i = 0; i < 3; i++) {
        delete triangles[i];
    }

    cout << "\n=== Завершення програми ===" << endl;

    return 0;
}