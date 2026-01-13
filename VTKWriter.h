#ifndef VTK_WRITER_H
#define VTK_WRITER_H

#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <iomanip>

class VTKWriter {
public:
    // 静态函数：直接调用，把当前的温度场写成一个 .vtk 文件
    static void write(const std::string& filename,
        int N,
        double dx,
        const std::vector<double>& T) {

        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open file " << filename << " for writing VTK." << std::endl;
            return;
        }

        // --- 1. 写文件头 (Header) ---
        file << "# vtk DataFile Version 3.0\n";
        file << "1D Heat Transfer Result\n"; // 标题
        file << "ASCII\n";                   // 格式
        file << "DATASET STRUCTURED_GRID\n"; // 网格类型：结构化网格

        // --- 2. 定义网格结构 (Dimensions) ---
        // 1D 网格在 VTK 里可以看作 Nx1x1 的 3D 网格
        file << "DIMENSIONS " << N << " 1 1\n";

        // --- 3. 定义坐标 (Points) ---
        file << "POINTS " << N << " double\n";
        for (int i = 0; i < N; ++i) {
            double x = i * dx;
            // VTK 需要 x, y, z 三个坐标，1D 问题 y=0, z=0
            file << x << " 0.0 0.0\n";
        }

        // --- 4. 定义数据 (Point Data) ---
        file << "POINT_DATA " << N << "\n";
        // 定义一个标量数据，名字叫 "Temperature"
        file << "SCALARS Temperature double 1\n";
        file << "LOOKUP_TABLE default\n";

        for (int i = 0; i < N; ++i) {
            file << std::fixed << std::setprecision(6) << T[i] << "\n";
        }

        file.close();
    }
};
#endif // !VTKWRITER_H
