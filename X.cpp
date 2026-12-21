// 初始化：基本形式：C++
#include <iostream>
#include <string>
using namespace std;

// 类：Car
class Car {
private:
    // 变量：属性
    string brand;
    int speed;
    bool exploded;
public:
    // 构造函数：品牌、速度和爆炸状态
    explicit Car(const string& carBrand) : brand(carBrand), speed(0), exploded(false) {}
    int getSpeed() const { return speed; }

    // 函数：功能：加速、减速
    void accelerate (int gas) {
        if (exploded) {
            cout << brand << "已爆炸，无法加速！" << endl;
            return;
        }
        if (speed == 378 && gas > 0) {
            exploded = true;
            cout << brand << "引擎过热爆表，跑车爆炸了！" << endl;
            return;
        }
        speed += gas;
        if (speed > 378) {
            speed = 378;
            cout << brand << "已达到最高速度！" << endl;
        }
    }
    void decelerate (int brake) {
        if (exploded) {
            cout << brand << "已爆炸，刹车无效！" << endl;
            return;
        }
        speed -= brake;
        if (speed < 0) {
            speed = 0;
            cout << brand << "已刹车！" << endl;
        }
    }

    // 函数：显示当前速度
    void show() const {
        cout << brand << " 当前速度：" << speed << " km/h\n";
    }
};

// 主函数：测试 Car 类
int main() {
  Car car("F1 | Red Bull");
  car.decelerate(1000);
  car.show();
  return 0;
}