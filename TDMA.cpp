#include"TDMA.h"
#include<iostream>

void TDMA::solve(const std::vector<double>& a,
	const std::vector<double>& b,
	const std::vector<double>& c,
	const std::vector<double>& d,
	std::vector<double>& x) {
	size_t n = d.size();
	
	//检查输入尺寸是否匹配
	if (a.size() != n || b.size() != n || c.size() != n) {
		std::cerr << "Error: Matrix demensions do not match" << std::endl;
		return;
	}
	
	//定义系数
	std::vector<double>c_prime(n);
	std::vector<double>d_prime(n);

	//--第一步正向消元--

	//处理第一行
	c_prime[0] = c[0] / b[0];
	d_prime[0] = d[0] / b[0];

	//处理中间行（1到n-2）
	for (int i = 1; i < n; i++) {
		double temp = b[i] - a[i] * c_prime[i - 1];
		if (i < n - 1) {
			c_prime[i] = c[i] / temp;
		}
		d_prime[i] = (d[i] - a[i] * d_prime[i - 1]) / temp;
	}

	//--第二步回代求解--
	//最后一个解
	x[n - 1] = d_prime[n - 1];
	
	//从倒数第二个解开始回代
	for (int i = n-2; i>=0; i--){
		x[i] = d_prime[i] - c_prime[i] * x[i + 1];
	}
 }