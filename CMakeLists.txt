cmake_minimum_required(VERSION 3.10)
project(OneDHeatTransfer)

set(CMAKE_CXX_STANDARD 14)
 
add_executable(1Dheat main.cpp SimulationConfig.h TDMA.h TDMA.cpp HeatSolver.h HeatSolver.cpp VTKWriter.h)

# ${CMAKE_CURRENT_SOURCE_DIR} 就是你的 D:\C++LIANXI\1D heat
# 这行命令让你可以直接写 #include "json.hpp"
target_include_directories(1Dheat PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 每次编译时，自动把源码目录下的 config.json 复制到编译输出目录(build)
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/config.json 
     DESTINATION ${CMAKE_CURRENT_BINARY_DIR})