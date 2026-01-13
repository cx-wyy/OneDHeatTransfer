#ifndef SIMULATIONCONFIG_H
#define SIMULATIONCONFIG_H

#include <string>
#include <fstream>
#include <iostream>
#include "json.hpp" // 引入 json 库

//为了方便使用，给命名空间起个别名
using json = nlohmann::json;

struct SimulationConfig {
    //--- 1 物理参数 ---
    double alpha = 93.0;      // 扩散系数
    double L = 31.0;          // 墙体厚度
    double T_initial = 38.0;  // 初始温度
    double T_boundary = 149.0;// 边界温度

    //--- 2 仿真控制参数 ---
    double total_time = 5.0;  // 仿真总时间
    double dt = 0.01;         // 时间步长
    int N = 31;               // 网格节点数

    /**
     * @brief 从 JSON 文件加载配置
     * @param filename json 文件名
     */
    void loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Warning: Could not open config file: " << filename
                << ". Using default values." << std::endl;
            return;
        }

        try {
            // 1. 解析 JSON
            json data = json::parse(file);

            // 2. 读取数据 (如果json里没有该字段，value()函数会使用默认值，这样更安全)
            // 语法: data.value("key_name", default_value)
            alpha = data.value("alpha", alpha);
            L = data.value("L", L);
            T_initial = data.value("T_initial", T_initial);
            T_boundary = data.value("T_boundary", T_boundary);
            total_time = data.value("total_time", total_time);
            dt = data.value("dt", dt);
            N = data.value("N", N);

            std::cout << "Configuration loaded from " << filename << std::endl;

        }
        catch (const json::parse_error& e) {
            std::cerr << "JSON Parse Error: " << e.what() << std::endl;
        }
    }
};

#endif // !SIMULATIONCONFIG_H