#include "01_video_reader.hpp"

std::vector<BulletPos> bullet_pos(const std::string& video_path) {
    cv::VideoCapture cap(video_path);  // 创建对象cap：捕获视频流
    if (!cap.isOpened()) {
        std::cerr << "无法打开视频文件：" << video_path << std::endl;
        return {};
    }

    cv::Mat frame;           // 存储每一帧
    int frame_idx = 0;       // 当前帧索引
    double fps = 60.0;       // 帧率

    std::vector<BulletPos> bullet_positions; 

    while (cap.read(frame)) {
        double timestamp = frame_idx / fps;  // 时间戳（秒）

        // 弹丸位置提取
        cv::Mat hsv, mask;
        cv::cvtColor(frame, hsv, cv::COLOR_BGR2HSV);

        cv::Scalar lower_blue(80, 0, 0);
        cv::Scalar higher_blue(150, 255, 255);  // 蓝色范围
        cv::inRange(hsv, lower_blue, higher_blue, mask);

        cv::morphologyEx(mask, mask, cv::MORPH_OPEN, cv::Mat());  // 去噪

        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        std::vector<cv::Point> max_contour;
        if (!contours.empty()) {
            double max_area = 0;
            for (auto& c : contours) {
                double area = cv::contourArea(c);
                if (area > max_area) {
                    max_area = area;
                    max_contour = c;
                }
            }
        }

        if (!max_contour.empty()) {
            cv::Point2f center;
            float radius;  // minEnclosingCircle 要求 float&
            cv::minEnclosingCircle(max_contour, center, radius);

            // 可视化标记（可选）
            cv::circle(frame, center, 1, cv::Scalar(0, 0, 255), -1);

            bullet_positions.push_back({center.x, center.y, timestamp});
        }

        frame_idx++;
    }

    cap.release();
    return bullet_positions;
}
