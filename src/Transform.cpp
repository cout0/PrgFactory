// 必须包含对应的头文件
#include "Transform.h"

// 构造函数实现：类名::函数名
Transform::Transform()
{
    // 初始化数组为0
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            mat[i][j] = 0.0;
        }
    }
}

// SetData实现
void Transform::SetData(double data, int row, int col)
{
    // 边界检查，避免数组越界
    if (row >= 0 && row < 4 && col >= 0 && col < 3)
    {
        mat[row][col] = data;
    }
}

// GetData实现（注意const要保留）
double Transform::GetData(int row, int col) const
{
    if (row >= 0 && row < 4 && col >= 0 && col < 3)
    {
        return mat[row][col];
    }
    return 0.0;
}

Transform Transform::Inverse() const
{
    Transform inv;

    // 取出当前旋转 R (3x3) 和平移 T (Tx,Ty,Tz)
    double R00 = GetData(0,0); double R01 = GetData(0,1); double R02 = GetData(0,2);
    double R10 = GetData(1,0); double R11 = GetData(1,1); double R12 = GetData(1,2);
    double R20 = GetData(2,0); double R21 = GetData(2,1); double R22 = GetData(2,2);
    double Tx  = GetData(3,0);
    double Ty  = GetData(3,1);
    double Tz  = GetData(3,2);

    // ==========================================
    // 步骤1：逆旋转 = 旋转矩阵转置 R^T
    // ==========================================
    inv.SetData(R00, 0,0);
    inv.SetData(R10, 0,1);
    inv.SetData(R20, 0,2);

    inv.SetData(R01, 1,0);
    inv.SetData(R11, 1,1);
    inv.SetData(R21, 1,2);

    inv.SetData(R02, 2,0);
    inv.SetData(R12, 2,1);
    inv.SetData(R22, 2,2);

    // ==========================================
    // 步骤2：计算逆平移 T' = -R^T * [Tx,Ty,Tz]
    // ==========================================
    double invTx = -(R00 * Tx + R10 * Ty + R20 * Tz);
    double invTy = -(R01 * Tx + R11 * Ty + R21 * Tz);
    double invTz = -(R02 * Tx + R12 * Ty + R22 * Tz);

    inv.SetData(invTx, 3,0);
    inv.SetData(invTy, 3,1);
    inv.SetData(invTz, 3,2);

    return inv;
}

// SetIdentity实现
void Transform::SetIdentity()
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            mat[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }
}

// 核心：列优先矩阵的3D点变换（匹配你给出的公式）
Point3D Transform::ApplyTransform(const Point3D point)
{
    // 1. 提取原始点的坐标
    double original_x = point.GetX();
    double original_y = point.GetY();
    double original_z = point.GetZ();

    // 2. 按你指定的列优先公式计算变换后坐标
    // X = T[0][0]*X + T[1][0]*Y + T[2][0]*Z + T[3][0]
    double new_x = mat[0][0] * original_x + mat[0][1] * original_y + mat[0][2] * original_z + mat[3][0];
    // Y = T[0][1]*X + T[1][1]*Y + T[2][1]*Z + T[3][1]
    double new_y = mat[1][0] * original_x + mat[1][1] * original_y + mat[1][2] * original_z + mat[3][1];
    // Z = T[0][2]*X + T[1][2]*Y + T[2][2]*Z + T[3][2]
    double new_z = mat[2][0] * original_x + mat[2][1] * original_y + mat[2][2] * original_z + mat[3][2];

    // 3. 返回变换后的3D点
    return Point3D(new_x, new_y, new_z);
}

// GetMat实现（核心：返回类型匹配）
const double (*Transform::GetMat() const)[3]
{
    return mat; // 直接返回私有数组mat的地址
}
