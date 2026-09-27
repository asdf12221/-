#include<iostream>

namespace controller{
class Controller{
public:
    //初始化参数
    Controller(
        double kp_, double ka_, double dt_, double v_target_
    ) :
        kp(kp_), ka(ka_), dt(dt_), v_target(v_target_){}
    
    //更新状态
        void update(){
        double err = v_target - v_current;
        u = kp * err;
        v_current += ka * u * dt;
    }
    //打印当前状态
    void print_status(int i){
        std::cout << "Step " << i << ": " << this->v_current << " u: " << this->u << std::endl;
    }
    void print_final(){
        std::cout << "Final speed: " << this->v_current << " error: " << this->v_target - this->v_current << std::endl;
    }
    //运行
    void run(){
        for(int i = 1; i <= 100; ++i){
            update();
            if (i % 10 == 0){
                print_status(i);
            }
        }
        print_final();
    }

private:
    double kp;
    double ka;
    double dt;
    double v_target;
    double v_current = 0.0;
    double u = 0.0;
};
}
using namespace controller;
int main(){
    Controller controller(0.1, 5, 0.1, 10.0);
    controller.run();
    return 0;
}