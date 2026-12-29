// 任务一：复杂类设计（封装性结构图全部要素）
// 抽象基类 Person + 派生类 Student
#include <iostream>
#include <cstring>
#include <string>
#include <sstream>
using namespace std;

// 它类对象成员所用的日期类
class Date {
private:
    int year, month, day;
public:
    Date(int y = 2000, int m = 1, int d = 1) : year(y), month(m), day(d) {}
    void print() const { cout << year << "-" << month << "-" << day; }
    bool sameDay(const Date& o) const {
        return month == o.month && day == o.day;
    }
};

// 抽象基类：含纯虚函数，不能实例化
class Person {
public:
    virtual void showRole() const = 0;   // 纯虚函数
    virtual ~Person() {}
};

class Student : public Person {
private:
    // 1) 基本类型变量
    int id;
    char* name;              // 指针成员，需要深拷贝
    double score;
    // 2) 常成员变量：只能在构造函数初始化列表中初始化
    const double MAX_SCORE;
    // 3) 静态成员变量：全类共享一份，类外定义初始化
    static int count;
    // 4) 它类对象成员：在初始化列表中构造
    Date birth;
public:
    // 三构之一：无参构造
    Student() : id(0), name(NULL), score(0), MAX_SCORE(100.0), birth() {
        name = new char[8];
        strcpy(name, "unknown");
        ++count;
        cout << "[构造] 无参构造 Student, count=" << count << endl;
    }
    // 三构之二：有参构造（带默认参数）
    Student(int i, const char* n, double s = 0,
            int y = 2000, int m = 1, int d = 1)
        : id(i), name(NULL), score(s), MAX_SCORE(100.0), birth(y, m, d) {
        name = new char[strlen(n) + 1];
        strcpy(name, n);
        ++count;
        cout << "[构造] 有参构造 Student(" << name << "), count=" << count << endl;
    }
    // 三构之三：拷贝构造（深拷贝，重新申请内存）
    Student(const Student& o)
        : id(o.id), name(NULL), score(o.score),
          MAX_SCORE(o.MAX_SCORE), birth(o.birth) {
        name = new char[strlen(o.name) + 1];
        strcpy(name, o.name);
        ++count;
        cout << "[构造] 拷贝构造 Student(" << name << "), count=" << count << endl;
    }
    // 一析：析构函数，释放动态内存
    ~Student() {
        cout << "[析构] ~Student(" << name << "), count=" << --count << endl;
        delete[] name;
    }

    // 普通成员函数：可访问全部成员
    void setName(const char* n) {
        delete[] name;
        name = new char[strlen(n) + 1];
        strcpy(name, n);
    }
    void setScore(double s) { score = (s > MAX_SCORE) ? MAX_SCORE : s; }
    // 内联函数：类内直接定义
    int getId() const { return id; }
    double getScore() const { return score; }

    // 常成员函数：只读不改，常对象只能调用常函数
    void print() const {
        cout << "Student{id=" << id << ", name=" << name
             << ", score=" << score << "/" << MAX_SCORE << ", birth=";
        birth.print();
        cout << "}" << endl;
    }
    // 实现纯虚函数
    void showRole() const { cout << name << " 的角色：学生" << endl; }

    // 静态成员函数：无 this，只能访问静态成员，可用类名调用
    static int getCount() { return count; }

    // 友元函数：绕过访问控制，直接访问私有数据
    friend bool isSameBirthday(const Student& a, const Student& b) {
        return a.birth.sameDay(b.birth);
    }
    // 友元重载 operator+：两名学生成绩相加得到总分
    friend double operator+(const Student& a, const Student& b) {
        return a.score + b.score;
    }
    // 友元重载流插入/提取运算符
    friend ostream& operator<<(ostream& os, const Student& s) {
        os << "[" << s.id << "] " << s.name << " score=" << s.score;
        return os;
    }
    friend istream& operator>>(istream& is, Student& s) {
        string n;
        is >> s.id >> n >> s.score;
        s.setName(n.c_str());
        return is;
    }
    // 前置 ++：成绩先加 1 再返回自身引用
    Student& operator++() { if (score < MAX_SCORE) ++score; return *this; }
    // 后置 ++：先保存旧值，成绩加 1，返回旧值（靠 int 参数区分）
    Student operator++(int) {
        Student old(*this);
        if (score < MAX_SCORE) ++score;
        return old;
    }
    // 赋值运算符重载：深拷贝赋值，防自赋值
    Student& operator=(const Student& o) {
        if (this != &o) {
            id = o.id;
            score = o.score;
            birth = o.birth;
            setName(o.name);   // 重新申请内存，避免浅拷贝
        }
        return *this;
    }
};

// 静态成员变量类外定义并初始化
int Student::count = 0;

int main() {
    cout << "=== 任务一：复杂类 Student ===" << endl;
    Student s1;                                   // 无参构造
    Student s2(1000, "ZhangWenbo", 92.5, 2007, 5, 20);
    Student s3(s2);                               // 拷贝构造（深拷贝）
    s3.setName("LiMing");                         // 改 s3 不影响 s2，验证深拷贝
    s1.setScore(88);
    s1.print();
    s2.print();
    s3.print();
    cout << "当前学生对象个数(类名调用静态函数) = "
         << Student::getCount() << endl;

    const Student s4(1001, "WangFang", 95, 2007, 5, 20);
    s4.print();                                   // 常对象调用常函数
    // s4.setScore(60);                           // 错误：常对象不能调用普通函数
    cout << "s2 与 s4 生日相同? "
         << (isSameBirthday(s2, s4) ? "是" : "否") << endl;
    cout << "s2 + s4 成绩之和 = " << (s2 + s4) << endl;

    cout << "前置++前 s1=" << s1 << endl;
    cout << "++s1 后  s1=" << ++s1 << endl;
    Student old = s1++;
    cout << "后置++返回旧值 old=" << old << ", s1=" << s1 << endl;

    Student s5;
    s5 = s2;                                      // 赋值运算符（深拷贝）
    s5.setName("ChenYu");
    cout << "赋值后 s5=" << s5 << "，s2 不受影响 s2=" << s2 << endl;

    istringstream iss("1002 ZhaoLei 85.5");      // 模拟键盘输入
    Student s6;
    iss >> s6;                                    // operator>>
    cout << "流提取读入 s6=" << s6 << endl;

    Person* p = &s2;                              // 基类指针指向派生类
    p->showRole();                                // 调用 Student 的实现
    cout << "=== main 结束，对象逆序析构 ===" << endl;
    return 0;
}
