#include "02_trajectory_model.hpp"
#include <ceres/ceres.h>
#include <ceres/problem.h>
#include <ceres/solver.h>
#include <iostream>


void bullet_fit(
    const std::vector<BulletPos>& positions,
    double &vx0,
    double &vy0,
    double &g,
    double &k){

    if(positions.empty()){
        std::cerr<<"动态数组 positions 是空的！"<<std::endl;
        return;
    }
    
    double x0 = positions[0].x;
    double y0 = positions[0].y;  //取第一帧的坐标作为初始位置

    ceres::Problem problem;  //创建问题对象

    ceres::LossFunction* loss_function = new ceres::HuberLoss(1.0);  //设置鲁棒核函数：1.0 是 delta（阈值），控制从平方误差到线性误差的过渡点

    for(const auto& pos : positions){  //遍历数组positions
        ceres::CostFunction* cost_function =  
            new ceres::AutoDiffCostFunction<BulletPosResidual, 2, 1, 1, 1, 1>(  //生成一个自动求导的代价函数
                new BulletPosResidual(pos.x, pos.y, pos.t, x0, y0)  //创建一个残差对象，保存当前帧的观测数据：pos.x, pos.y, pos.t 和固定的起点 (x0, y0)
        );

        problem.AddResidualBlock(
            cost_function,
            loss_function,
            &vx0, &vy0, &g, &k);  //理解：“在 problem 里添加一个误差来源，它用 cost_function 来算误差，目标是调节 vx0, vy0, g, k，使得预测轨迹接近观测轨迹。”
    }
    
    /*参数约束*/
    problem.SetParameterLowerBound(&g, 0, 100);  //第二个参数：g 是标量，就写 0
    problem.SetParameterUpperBound(&g, 0, 1000);
    problem.SetParameterLowerBound(&k, 0, 0.01);
    problem.SetParameterUpperBound(&k, 0, 1);

    /*配置求解器*/
    ceres::Solver::Options options;  //options：设置求解策略
    options.linear_solver_type = ceres::DENSE_QR;  //设置 线性子问题的求解方式
    options.minimizer_progress_to_stdout = true;  //在终端打印优化迭代过程

    ceres::Solver::Summary summary;  //summary：保存结果和状态
    ceres::Solve(options, &problem, &summary);  //Solve()：运行求解器

    std::cout<<"x0 = "<<x0<<std::endl;
    std::cout<<"y0 = "<<y0<<std::endl;

    }