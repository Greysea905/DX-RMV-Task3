#pragma once

#include<opencv2/opencv.hpp>
#include <vector>
#include <string>

struct BulletPos {
    float x;
    float y;
    double t;  // 时间戳
};

std::vector<BulletPos> bullet_pos(const std::string& video_path);