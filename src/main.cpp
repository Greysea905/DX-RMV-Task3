#include "01_video_reader.hpp"
#include "02_trajectory_model.hpp"

#include <iostream>
#include <cmath>

void estimate_initial_velocity(const std::vector<BulletPos>& positions, double& vx0, double& vy0);

int main() {
    std::string video_path = "/home/niki/RM/RMV-Task3-ceres/video_raw/video.mp4";
    

    /*获取所有帧的弹丸位置*/
    std::vector<BulletPos> positions = bullet_pos(video_path);

    if (positions.empty()) {
        std::cerr << "没有提取到弹丸位置，检查视频路径或阈值设置。" << std::endl;
        return -1;
    }

    /* 输出前10帧
    std::cout << "提取到 " << positions.size() << " 帧弹丸位置" << std::endl;
    for (size_t i = 0; i < positions.size() && i < 10; ++i) {
        std::cout << "Frame " << i 
                  << ": x=" << positions[i].x 
                  << ", y=" << positions[i].y 
                  << ", t=" << positions[i].t << "s" << std::endl;
    }*/

    double vx0, vy0;
    estimate_initial_velocity(positions, vx0, vy0);

    double g = 100.0;
    double k = 0.05;

    bullet_fit(positions, vx0, vy0, g, k);

    std::cout << "\n拟合结果: " << std::endl;
    std::cout << "初始速度 vx0 = " << vx0 << " px/s" << std::endl;
    std::cout << "初始速度 vy0 = " << vy0 << " px/s" << std::endl;
    std::cout << "重力 g = " << g << " px/s²" << std::endl;
    std::cout << "阻力系数 k = " << k << std::endl;

    return 0;
}


void estimate_initial_velocity(const std::vector<BulletPos>& positions, double& vx0, double& vy0){
    int N = std::min(2,(int)positions.size());
    double dx = positions[N-1].x - positions[0].x;
    double dy = positions[N-1].y - positions[0].y;
    double dt = positions[N-1].t - positions[0].t;

    vx0 = dx / dt;
    vy0 = dy / dt;
}
