#pragma once

#include "ceres/ceres.h"
#include <vector>
#include "01_video_reader.hpp"  


struct BulletPosResidual {
    BulletPosResidual(double x_obs, double y_obs, double t, double x0, double y0)
        :x_obs_(x_obs),y_obs_(y_obs),t_(t), x0_(x0), y0_(y0) {}  
    //初始化列表，把传入的参数 x_obs, y_obs, t 直接赋值给类(BulletPosResidual)的成员变量 x_obs_, y_obs_, t_
    //让残差函数里使用固定的起始坐标 x0, y0 
    
    template <typename T>
    bool operator()(const T* const vx0, const T* const vy0, const T* const g, const T* const k, T* residuals) const{

        T exp_kt = ceres::exp(-(*k) * T(t_));   
        // exp(-k t)

        T x_pred = T(x0_) + (*vx0) / (*k) * (T(1.0) - exp_kt);  
        // x_pred = x0 + vx0/k * (1 - e^{-k t})

        T y_pred = T(y0_) + ((*vy0) - (*g) / (*k)) * (T(1.0) - exp_kt) / (*k) + ((*g) / (*k)) * T(t_);  
        // y_pred = y0 + (vy0 - g/k)/k * (T(1.0) - e^{-k t}) + (g/k) * t  (!!由于坐标系向右向下为正，且g限制为正，对公式进行了修正。)

        residuals[0] = x_pred - T(x_obs_);
        residuals[1] = y_pred - T(y_obs_);

        return true;
    }

    private:
        double x_obs_;
        double y_obs_;
        double t_;
        double x0_;  // 保存第一帧的 x 坐标
        double y0_;  // 保存第一帧的 y 坐标
};


void bullet_fit(
    const std:: vector<BulletPos>& positions,
    double& vx0,
    double& vy0,
    double& g,
    double& k);