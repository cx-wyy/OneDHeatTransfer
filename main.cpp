#include<iostream>
#include "HeatSolver.h"
#include "SimulationConfig.h"
#include<string>

int main() {
	//创建仿真配置
	SimulationConfig config;
	config.loadFromFile("config.json");
	std::cout << "---Simulation started---" << std::endl;
	std::cout << "Grid Points:" << config.N << ", dx :" << config.L / (config.N - 1) << " cm" << std::endl;
	std::cout << "Time Step: " << config.dt << " hour" << ", Total Time: " << config.total_time << " hour" << std::endl;
	
	//创建求解器
	HeatSolver solver(config);
	
	//初始化温度分布
	solver.initialize();

	//保存0时刻状态
	std::string filename = "result.csv";
	solver.saveResult(filename, 0.0);
	
	//仿真主循环
	double currentTime = 0.0;
	int step = 0;
	while (currentTime < config.total_time) {
		currentTime += config.dt;
		step++;
		solver.solverStep(); //计算下一时刻温度
		
		//每隔一定步数保存结果
		if (step % 10 == 0) {
			// 生成文件名：solution_0.vtk, solution_1.vtk ...
			std::string vtkName = "solution_" + std::to_string(step) + ".vtk";

			// 调用我们刚写的接口
			solver.saveVTK(vtkName);

			std::cout << "Step " << step << " saved to " << vtkName << std::endl;
		}
	}
	std::cout << "---Simulation Finished---" << std::endl;
	std::cout << "Results saved to " << filename << std::endl;
	
	return 0;
}