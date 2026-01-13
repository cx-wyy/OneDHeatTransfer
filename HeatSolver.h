#ifndef HEARSOLVER_H
#define HEARSOLVER_H

#include <vector>
#include <string>
#include "SimulationConfig.h"
#include "VTKWriter.h"

class HeatSolver {
private:
	//---成员变量---
	SimulationConfig config;//保存配置副本
	std::vector<double> T; //存放当前时刻的温度
	double dx; //网格步长

public:
	//---成员函数---

	// 1. 构造函数（接受配置，算出dx）
	HeatSolver(const SimulationConfig& cfg);

	//2.初始化温度：把T全部设为38，边界设为149
	void initialize();

	//3.核心计算：调用TDMA求解下一时刻温度
	void solverStep();

	//4. 辅助功能：保存结果到CSV
	void saveResult(const std::string& filename, double currenttime);
	//5. 辅助功能：保存结果到VTK
	void saveVTK(const std::string& filename) {
		// 把自己的 N, dx, T 传给工具
		VTKWriter::write(filename, config.N, dx, T);
	}
};
#endif // HEARSOLVER_H
