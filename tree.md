~~~
├── CMakeLists.txt
├── include                             # 头文件
│   ├── 01_video_reader.hpp
│   └── 02_trajectory_model.hpp
├── README.md
├── src
│   ├── 01_video_reader.cpp             # 视频数据读取与弹丸位置提取
│   ├── 02_trajectory_model.cpp         # Ceres 求解器
│   └── main.cpp                        # 主函数
├── video_raw                           # 原视频
│   └── video.mp4
└── video_result                        # 拟合结果可视化
    └── video_result.mp4
~~~