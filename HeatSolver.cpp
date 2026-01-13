#include "TDMA.h"
#include "HeatSolver.h"
#include <cmath>
#include <fstream>
#include <iostream>

// 1.构造函数
HeatSolver::HeatSolver(const SimulationConfig& cfg)
	:config(cfg) {
	dx = config.L / (config.N - 1); //计算网格步长
	T.resize(static_cast<size_t>(config.N)); //调整温度数组大小
}

//2.初始化温度
 void HeatSolver::initialize() {
	 for (int i = 0; i < config.N ; ++i) {
		 if (i == 0 || i == config.N - 1) {
			T[i] = config.T_boundary; //边界温度
		}
		else {
			T[i] = config.T_initial; //初始温度
		}
	 }
	}

 //3.核心计算
 void HeatSolver::solverStep() {
	 int n = config.N;
	 /**
	 * @brief 求解无量纲参数r
	 * @detail
	 * r = alpha * dt / dx^2
	 */
	 double r = (config.alpha * config.dt) / (dx * dx);

	 //准备TDMA需要的向量
	 std::vector<double> a(n, 0.0); //下对角线
	 std::vector<double> b(n, 0.0); //主对角线
	 std::vector<double> c(n, 0.0); //上对角线
	 std::vector<double> d(n, 0.0); //常数项

	 //填充矩阵
	 for (int i = 1; i < n - 1; ++i) {
		 a[i] = -r;
		 b[i] = 1 + 2 * r;
		 c[i] = -r;
		 d[i] = T[i];
	 }

	 //处理边界条件
	 //左边界
	 b[0] = 1.0;
	 c[0] = 0.0;
	 d[0] = config.T_boundary;

	 //右边界
	 a[n - 1] = 0.0;
	 b[n - 1] = 1.0;
	 d[n - 1] = config.T_boundary;
	 TDMA::solve(a, b, c, d, T); //调用TDMA求解

 }

 //4.辅助功能
 void HeatSolver::saveResult(const std::string& filename, double currenttime) {
	 std::ofstream file;
	 if (currenttime == 0.0) {
		 file.open(filename, std::ios::out); //第一次写入，覆盖文件
		 file << " Time , Node_Index , Position , Temperature\n";
	 }
	 else {
		 file.open(filename, std::ios::app); //追加写入
	 }
	 if (!file.is_open())
	 {
		 std::cerr << "Error: Cannot open file" << filename << std::endl;
		 return;
	 }
	 for (int i = 0; i < config.N ; ++i)
	 {
		 double Position = i * dx;
		 file << currenttime << ","
			 << i << ","
			 << Position << ","
			 << T[i] << "\n";
	 }
	 file.close();
 }
