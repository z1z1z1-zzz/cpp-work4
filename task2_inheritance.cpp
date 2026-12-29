// 任务二：三种继承方式与同名覆盖、赋值兼容性验证
#include <iostream>
using namespace std;

class base {
public:
    int a;                    // 公有成员
protected:
    int b;                    // 保护成员
private:
    int c;                    // 私有成员
    static int count;         // 私有静态成员：统计对象个数
public:
    base(int a_ = 1, int b_ = 2, int c_ = 3) : a(a_), b(b_), c(c_) {
        ++count;
        cout << "[构造] base(a=" << a << ",b=" << b << ",c=" << c
             << "), count=" << count << endl;
    }
    base(const base& o) : a(o.a), b(o.b), c(o.c) {
        ++count;
        cout << "[构造] base 拷贝构造, count=" << count << endl;
    }
    ~base() {
        cout << "[析构] ~base, count=" << --count << endl;
    }
    void print() {
        cout << "base::print() a=" << a << ", b=" << b << ", c=" << c << endl;
    }
    static int Manage() { return count; }   // 统计对象创建个数
};
int base::count = 0;

// 公有继承：基类 public->public，protected->protected，private 不可直接访问
class derived1 : public base {
public:
    int a;                    // 同名变量，隐藏基类的 a
    derived1(int a_ = 10, int b_ = 20, int c_ = 30, int da = 100)
        : base(a_, b_, c_), a(da) {
        cout << "[构造] derived1(公有继承), 自身 a=" << a << endl;
    }
    ~derived1() { cout << "[析构] ~derived1" << endl; }
    void print() {            // 同名函数，隐藏基类的 print()
        cout << "derived1::print() 自身a=" << a
             << ", 基类a=" << base::a << ", b=" << b
             << " (c 是基类私有成员，类内也不能直接访问)" << endl;
    }
    void accessInClass() {
        cout << "derived1 类内访问: a(自身)=" << a << ", base::a=" << base::a
             << ", b=" << b << "；c 不可访问" << endl;
    }
};

// 保护继承：基类 public/protected 都变成 protected
class derived2 : protected base {
public:
    derived2(int a_ = 11, int b_ = 22, int c_ = 33) : base(a_, b_, c_) {
        cout << "[构造] derived2(保护继承)" << endl;
    }
    ~derived2() { cout << "[析构] ~derived2" << endl; }
    void accessInClass() {
        cout << "derived2 类内访问: a=" << a << ", b=" << b
             << "；c 不可访问" << endl;
        print();              // 类内可调用基类 print()
    }
};

// 私有继承：基类 public/protected 都变成 private
class derived3 : private base {
public:
    derived3(int a_ = 12, int b_ = 24, int c_ = 36) : base(a_, b_, c_) {
        cout << "[构造] derived3(私有继承)" << endl;
    }
    ~derived3() { cout << "[析构] ~derived3" << endl; }
    void accessInClass() {
        cout << "derived3 类内访问: a=" << a << ", b=" << b
             << "；c 不可访问" << endl;
        print();
    }
};

int main() {
    cout << "=== 任务二：三种继承方式 ===" << endl;
    {
        derived1 d1;
        d1.accessInClass();
        cout << "类外访问 d1.a = " << d1.a << " (派生类自身的 a)" << endl;
        cout << "类外访问 d1.base::a = " << d1.base::a << " (基类的 a)" << endl;
        // d1.b;   // 错误：protected 成员类外不可访问
        // d1.c;   // 错误：private 成员类外不可访问
        d1.print();           // 调用派生类 print()，同名覆盖
        d1.base::print();     // 作用域限定调用基类 print()
        cout << "当前 base 子对象总数 Manage() = " << base::Manage() << endl;

        // 赋值兼容性：公有派生类对象可赋给基类指针/引用/对象
        base* p = &d1;
        cout << "基类指针 p=&d1, p->a = " << p->a << ", ";
        p->print();           // print 非虚函数，按指针类型调用 base::print()
        base& r = d1;
        cout << "基类引用 r=d1, r.a = " << r.a << endl;
        base obj = d1;        // 对象赋值：只拷贝基类部分（对象切片）
        cout << "基类对象 obj=d1, ";
        obj.print();
    }
    cout << "--- derived1 作用域结束 ---" << endl;
    {
        derived2 d2;
        d2.accessInClass();
        // d2.a;       // 错误：保护继承后 a 成为 protected，类外不可访问
        // d2.print(); // 错误：同理
        // base* p = &d2; // 错误：保护继承不是赋值兼容的
    }
    {
        derived3 d3;
        d3.accessInClass();
        // d3.a;       // 错误：私有继承后 a 成为 private
        // base* p = &d3; // 错误：私有继承不是赋值兼容的
    }
    cout << "全部对象析构后 Manage() = " << base::Manage() << endl;
    cout << "=== 结束 ===" << endl;
    return 0;
}
