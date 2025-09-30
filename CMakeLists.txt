cmake_minimum_required(VERSION 3.16)
project(BallTrajectory)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Ceres REQUIRED)
find_package(OpenCV REQUIRED)

find_package(Eigen3 REQUIRED)

include_directories(${PROJECT_SOURCE_DIR}/include)


set(SOURCES 
    src/main.cpp 
    src/01_video_reader.cpp 
    src/02_trajectory_model.cpp 
)

add_executable(ball_t ${SOURCES})

target_include_directories(ball_t PRIVATE ${EIGEN3_INCLUDE_DIR})

target_link_libraries(ball_t PRIVATE
    ceres
    ${OpenCV_LIBS}
)



