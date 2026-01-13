#ifndef TDMA_H
#define TDMA_H
#include <vector>

//三对角矩阵求解器（Thomas algorithm)
class TDMA {
public:
	/**
	*@brief 求解三对角矩阵方程组Ax=d
	* @param a 下对角线元素数组，长度为n,
	* @param b 主对角线元素数组，长度为n
	* @param c 上对角线元素数组，长度为n
	* @param d 常数项数组，长度为n
	* @param x 解向量数组，长度为n
	*/
	static void solve ( const std::vector<double>& a,
						const std::vector<double>& b,
						const std::vector<double>& c,
						const std::vector<double>& d,
						std::vector<double>& x);
};
#endif // !TDMA_H
