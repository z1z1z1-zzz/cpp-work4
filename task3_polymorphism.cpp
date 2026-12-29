// 任务三：抽象基类 MyShape 与静态多态、动态多态
#include <iostream>
#include <cmath>
using namespace std;

const double PI = 3.14159265358979;

// 抽象基类：接口全部为纯虚函数
class MyShape {
public:
    virtual double area() const = 0;       // 面积
    virtual double perimeter() const = 0;  // 周长
    virtual void print() const = 0;        // 信息输出
    virtual ~MyShape() {}                  // 虚析构，保证正确释放
};

// 派生类一：圆（在此实现静态多态：函数重载 + 运算符重载）
class Circle : public MyShape {
private:
    double r;
public:
    Circle() : r(1.0) {}                          // 重载构造1：无参
    Circle(double r_) : r(r_) {}                  // 重载构造2：一个参数
    Circle(double x, double y) : r(sqrt(x*x + y*y)) {} // 重载构造3：由点坐标定半径
    double area() const { return PI * r * r; }
    double perimeter() const { return 2 * PI * r; }
    void print() const {
        cout << "Circle(r=" << r << ") 面积=" << area()
             << " 周长=" << perimeter() << endl;
    }
    // 运算符重载 +
    Circle operator+(const Circle& o) const { return Circle(r + o.r); }
    // 前置 ++
    Circle& operator++() { ++r; return *this; }
    // 后置 ++
    Circle operator++(int) { Circle old(*this); ++r; return old; }
    // 赋值运算符 =
    Circle& operator=(const Circle& o) {
        if (this != &o) r = o.r;
        return *this;
    }
    // 流插入运算符 <<（友元）
    friend ostream& operator<<(ostream& os, const Circle& c) {
        os << "Circle(r=" << c.r << ")";
        return os;
    }
};

// 派生类二：矩形
class Rectangle : public MyShape {
private:
    double w, h;
public:
    Rectangle(double w_ = 1, double h_ = 1) : w(w_), h(h_) {}
    double area() const { return w * h; }
    double perimeter() const { return 2 * (w + h); }
    void print() const {
        cout << "Rectangle(w=" << w << ",h=" << h << ") 面积=" << area()
             << " 周长=" << perimeter() << endl;
    }
};

// 派生类三：三角形
class Triangle : public MyShape {
private:
    double a, b, c;
public:
    Triangle(double a_ = 3, double b_ = 4, double c_ = 5)
        : a(a_), b(b_), c(c_) {}
    double area() const {                 // 海伦公式
        double s = (a + b + c) / 2;
        return sqrt(s * (s - a) * (s - b) * (s - c));
    }
    double perimeter() const { return a + b + c; }
    void print() const {
        cout << "Triangle(" << a << "," << b << "," << c << ") 面积="
             << area() << " 周长=" << perimeter() << endl;
    }
};

// 基类引用实现动态多态
void showByRef(const MyShape& s) { s.print(); }

int main() {
    cout << "=== 任务三：静态多态（编译期确定） ===" << endl;
    Circle c1;                 // 无参构造
    Circle c2(2.0);            // 一个参数构造
    Circle c3(3.0, 4.0);       // 两个参数构造，r=5
    cout << "c1=" << c1 << " c2=" << c2 << " c3=" << c3 << endl;
    Circle c4 = c1 + c2;       // operator+
    cout << "c4 = c1 + c2 = " << c4 << endl;
    cout << "++c4 = " << ++c4 << endl;          // 前置++
    Circle c5 = c4++;                            // 后置++
    cout << "c5 = c4++ 得 c5=" << c5 << ", c4=" << c4 << endl;
    c5 = c3;                                     // operator=
    cout << "c5 = c3 后 c5=" << c5 << endl;

    cout << "=== 任务三：动态多态（运行期确定） ===" << endl;
    MyShape* shapes[3];                          // 基类指针数组
    shapes[0] = new Circle(2.0);
    shapes[1] = new Rectangle(3.0, 4.0);
    shapes[2] = new Triangle(3.0, 4.0, 5.0);
    double total = 0;
    for (int i = 0; i < 3; ++i) {
        shapes[i]->print();                      // 按实际对象类型调用
        total += shapes[i]->area();
    }
    cout << "三种图形面积之和 = " << total << endl;
    Rectangle rect(5.0, 6.0);
    cout << "基类引用调用: ";
    showByRef(rect);
    for (int i = 0; i < 3; ++i) delete shapes[i]; // 虚析构正确释放
    cout << "=== 结束 ===" << endl;
    return 0;
}
