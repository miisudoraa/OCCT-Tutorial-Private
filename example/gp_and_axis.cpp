#pragma once
/**
 * @file    gp_and_axis.cpp
 * @brief   案例 01：gp 基础族 —— 点、向量、方向、轴、坐标系、变换
 *
 * 案例目标：
 *   1. 分清 gp_Pnt / gp_Vec / gp_Dir 三者的语义差别（这是最容易混的地方）；
 *   2. 会用 gp_Ax1 描述"一条轴线"，用 gp_Ax2 描述"一个坐标系"；
 *   3. 会用 gp_Trsf 移动一个点，也会用它移动一个坐标系。
 *
 * 说明：
 *   gp_* 这些类是"参数"，本身不产生几何，所以本案例以控制台打印为主。
 *   每一条结论都必须能从输出里直接看到，不做"建完就丢"的演示。
 *   产物：控制台输出，不写文件。
 */

#include <gp_Pnt.hxx>            // 点：只有位置，没有方向
#include <gp_Vec.hxx>            // 自由向量：有方向也有长度，不会被归一化
#include <gp_Dir.hxx>            // 单位方向：只有方向没有长度，构造时自动归一化
#include <gp_Ax1.hxx>            // 轴：一个点 + 一个方向 = 一条无限长轴线
#include <gp_Ax2.hxx>            // 坐标系：原点 + 主方向(Z) + X 参考方向，Y 由右手定则推出
#include <gp_Trsf.hxx>           // 变换：平移 / 旋转 / 镜像 / 等比缩放
#include <Precision.hxx>         // OCCT 默认容差：Confusion()=1e-7，Angular()=1e-12
#include <Standard_ConstructionError.hxx> // gp_Dir 传零向量时抛出的异常类型

#include <iostream>

namespace
{
// 打印一个点
void printPnt(const char* tag, const gp_Pnt& p)
{
	std::cout << tag << " = (" << p.X() << ", " << p.Y() << ", " << p.Z() << ")\n";
}

// 打印一个向量，连同它的长度一起输出
void printVec(const char* tag, const gp_Vec& v)
{
	std::cout << tag << " = (" << v.X() << ", " << v.Y() << ", " << v.Z() << ")"
		<< "，长度 = " << v.Magnitude() << "\n";
}

// 打印一个坐标系：原点、主方向(Z)、X 参考方向，以及由右手定则推出的 Y 方向
// 输出里偶尔出现的 -0 是浮点负零，等价于 0，不用管
void printAx2(const char* tag, const gp_Ax2& ax)
{
	const gp_Pnt o = ax.Location();
	const gp_Dir n = ax.Direction();
	const gp_Dir x = ax.XDirection();
	const gp_Dir y = ax.YDirection();
	std::cout << tag << "\n"
		<< "      原点 = (" << o.X() << ", " << o.Y() << ", " << o.Z() << ")"
		<< "，主方向 Z = (" << n.X() << ", " << n.Y() << ", " << n.Z() << ")"
		<< "，X = (" << x.X() << ", " << x.Y() << ", " << x.Z() << ")"
		<< "，Y = (" << y.X() << ", " << y.Y() << ", " << y.Z() << ")\n";
}
}

static void gp_and_axis_Test()
{
	// 圆周率：OCCT 所有角度都是弧度制，这里自己给常量比 M_PI 稳，省得依赖 _USE_MATH_DEFINES
	const double PI = 3.14159265358979323846;

	// ==================== 1. 点 gp_Pnt ====================
	// 点只表示位置，没有方向、没有大小。
	gp_Pnt point1(0, 0, 0);   // x y z 坐标
	gp_Pnt point2(2, 0, 0);

	// 两点距离：Distance() 直接给欧氏距离
	const double distance = point1.Distance(point2);
	std::cout << "1. 点 gp_Pnt：\n";
	std::cout << "   两点距离 = " << distance << "（点只表示位置）\n";

	// 点沿向量平移：Translated() 返回"一个新的点"，point1 本身不会被修改
	gp_Pnt point3 = point1.Translated(gp_Vec(1, 2, 3));
	printPnt("   point1 沿 (1,2,3) 平移后得到的新点", point3);           // (1,2,3)
	printPnt("   point1 本身没有变", point1);                             // (0,0,0)

	// ==================== 2. 向量 gp_Vec ====================
	// gp_Vec 是自由向量：既有方向也有长度，构造时【不会】归一化。
	gp_Vec vector1(0, 1, 0);            // 长度 1
	gp_Vec vector2(3, 0, 0);            // 长度 3
	gp_Vec vector3(point1, point2);     // 两点之差 = 终点 - 起点，长度等于两点距离

	std::cout << "\n2. 向量 gp_Vec：\n";
	printVec("   vector1", vector1);                        // 长度 1
	printVec("   vector2", vector2);                        // 长度 3
	printVec("   vector3 = point2 - point1", vector3);      // 长度 2

	// 向量运算：点乘判断垂直，叉乘求法向，后面的放样、面法向都要用
	const double dot = vector2.Dot(vector1);                // 3*0 + 0*1 + 0*0 = 0，说明两向量垂直
	gp_Vec cross = vector2.Crossed(vector1);                // (3,0,0) x (0,1,0) = (0,0,3)
	std::cout << "   vector2 · vector1 = " << dot << "（为 0 表示互相垂直）\n";
	printVec("   vector2 × vector1", cross);

	// 判断两个向量是否相等：方向相同 + 长度相同，且都允许容差。
	// 参数含义：LinearTolerance 是长度容差，AngularTolerance 是方向角容差。
	// 浮点数不能直接用 ==，必须带容差，这是 OCCT 里所有比较的通用做法。
	const bool sameAsItself = vector1.IsEqual(gp_Vec(0, 1, 0), Precision::Confusion(), Precision::Angular());
	const bool sameAsOther = vector1.IsEqual(gp_Vec(1, 0, 0), Precision::Confusion(), Precision::Angular());
	std::cout << std::boolalpha;
	std::cout << "   vector1 与 (0,1,0) 相等：" << sameAsItself << "\n"; // true
	std::cout << "   vector1 与 (1,0,0) 相等：" << sameAsOther << "\n";  // false：长度一样，方向不同
	std::cout << std::noboolalpha;

	// ==================== 3. 方向 gp_Dir ====================
	// gp_Dir 只表示方向，构造时【自动归一化】，所以它没有"长度"这个概念。
	gp_Dir unitVector1(1, 0, 0);                     // 本来就是单位方向
	gp_Dir unitFromVec(0, 5, 0);                     // 传 (0,5,0)，内部被压成 (0,1,0)
	gp_Dir unitFromPnt(gp_Vec(point1, point2));      // 由两点方向得到 (1,0,0)

	std::cout << "\n3. 方向 gp_Dir：\n";
	std::cout << "   gp_Dir(0,5,0) 归一化后 = (" << unitFromVec.X() << ", " << unitFromVec.Y() << ", " << unitFromVec.Z() << ")\n";
	std::cout << "   gp_Dir 由两点方向得到 = (" << unitFromPnt.X() << ", " << unitFromPnt.Y() << ", " << unitFromPnt.Z() << ")\n";
	// gp_Dir 和 gp_Vec 之间可以互相转换：转成 gp_Vec 时长度变为 1
	std::cout << "   gp_Vec(unitVector1) 的长度 = " << gp_Vec(unitVector1).Magnitude() << "\n";

	// 坑：方向不能是零向量，传 (0,0,0) 会抛 Standard_ConstructionError，
	// 而不是返回一个空对象，所以调用方要能接住这个异常。
	try
	{
		gp_Dir badDir(0, 0, 0);
		std::cout << "   这一行不会被执行到\n";
	}
	catch (const Standard_ConstructionError&)
	{
		std::cout << "   gp_Dir(0,0,0) 抛出 Standard_ConstructionError（方向不能为零向量）\n";
	}

	// ==================== 4. 轴 gp_Ax1 ====================
	// 轴 = 一个点 + 一个方向，描述的是一条【无限长直线】。
	// 它的典型用途：旋转轴（BRepPrimAPI_MakeRevol）、镜像轴、对称轴。
	// 注意第二个参数是 gp_Dir，不是 gp_Vec：
	// 写成 gp_Ax1(point1, vector1) 也能编译，是因为 gp_Dir 有从 gp_Vec 的隐式转换，
	// 但语义上"轴的方向"必须是单位方向，建议直接写 gp_Dir，避免别人误以为能带长度。
	gp_Ax1 axis1(point1, gp_Dir(0, 1, 0));    // 过原点、沿 +Y 的轴线

	std::cout << "\n4. 轴 gp_Ax1：\n";
	printPnt("   轴上的一点", axis1.Location());
	std::cout << "   轴的方向 = (" << axis1.Direction().X() << ", " << axis1.Direction().Y() << ", " << axis1.Direction().Z() << ")\n";
	std::cout << "   （轴只描述直线，没有起点终点之分，所以叫\"一点 + 一方向\"）\n";

	// ==================== 5. 坐标系 gp_Ax2 ====================
	// gp_Ax2 = 原点 + 主方向(Z) + X 参考方向。
	// 只给两个方向就够了：Y 不用给，由右手定则 Y = Z × X 自动算出来。
	// 这就是为什么 MakeCylinder / MakeBox 只要一个 gp_Ax2 就能把形状"摆好"。
	gp_Ax2 axis2(point1, gp_Dir(0, 0, 1), gp_Dir(1, 0, 0)); // 原点、主轴 +Z、X 参考方向 +X

	std::cout << "\n5. 坐标系 gp_Ax2：\n";
	printAx2("   axis2（原点 + Z 主方向 + X 参考方向）", axis2);
	std::cout << "   注意 Y = Z × X = (0,0,1) × (1,0,0) = (0,1,0)，是推出来的，不是给出来的\n";

	// ==================== 6. gp_Trsf：移动一个点 ====================
	// gp_Trsf 本身是"变换"，可以理解成一个 4x4 矩阵的封装，不作用于对象时它什么也不改。
	// 用它的方式只有两种：让它去变换一个对象，或者把它传给别的 API。

	// 6.1 平移变换：让点沿 (10,0,0) 走
	gp_Trsf moveTrsf;
	moveTrsf.SetTranslation(gp_Vec(10, 0, 0));
	gp_Pnt pointMoved = point2.Transformed(moveTrsf);   // Transformed() 返回新点，原 point2 不变
	printPnt("\n6. gp_Trsf 移动点：\n   point2 平移 (10,0,0) 后", pointMoved);   // (12,0,0)

	// 6.2 旋转变换：绕 Z 轴转 90°，(2,0,0) 应该转到 (0,2,0)
	// 坑：SetRotation 的角度单位是【弧度】，不是度，写 90 会转成 90 弧度。
	gp_Trsf rotZ;
	rotZ.SetRotation(gp_Ax1(gp_Pnt(0, 0, 0), gp_Dir(0, 0, 1)), 90.0 * PI / 180.0);
	gp_Pnt pointRotated = point2.Transformed(rotZ);
	printPnt("   point2 绕 Z 轴转 90° 后", pointRotated);                     // 约 (0,2,0)：x 会带 1e-16 级浮点残差

	// 6.3 组合顺序：trsf = A * B 表示"先做 B，再做 A"，和矩阵乘法一致，左边后作用。
	// 顺序写反，结果完全不同，后面做装配位姿（案例 20）会反复用到这个规则。
	gp_Trsf shift;
	shift.SetTranslation(gp_Vec(10, 0, 0));
	printPnt("   先转后移 shift * rotZ", point2.Transformed(shift * rotZ));    // 约 (10,2,0)
	printPnt("   先移后转 rotZ * shift", point2.Transformed(rotZ * shift));    // 约 (0,12,0)

	// ==================== 7. gp_Trsf：移动一个坐标系 ====================
	// gp_Ax2 也能被变换，方法是 Transform()，它直接修改自己（原地变换，没有返回值）。
	// 所以这里先复制一份再动，避免把上面演示用的 axis2 改掉。

	// 7.1 纯平移：只改原点，三个方向都不变
	gp_Ax2 axShifted = axis2;
	axShifted.Transform(shift);
	printAx2("\n7. gp_Trsf 移动坐标系：\n   axis2 平移 (10,0,0) 后", axShifted);

	// 7.2 纯旋转：绕 Y 轴转 90°，主方向 +Z 会变成 +X，X 参考方向 (1,0,0) 变成 (0,0,-1)
	gp_Trsf rotY;
	rotY.SetRotation(gp_Ax1(gp_Pnt(0, 0, 0), gp_Dir(0, 1, 0)), 90.0 * PI / 180.0);
	gp_Ax2 axRotated = axis2;
	axRotated.Transform(rotY);
	printAx2("   axis2 绕 Y 轴转 90° 后", axRotated);

	// 7.3 平移 + 旋转一起：原点搬到 (10,0,0)，主轴从 +Z 变成 +X
	// 这就是"摆放一个零件"的完整表达：位置 + 朝向，全部由 gp_Trsf 决定。
	gp_Trsf fullTrsf = shift * rotY;
	gp_Ax2 axMoved = axis2;
	axMoved.Transform(fullTrsf);
	printAx2("   axis2 先绕 Y 转 90° 再平移 (10,0,0) 后", axMoved);

	// 小结：
	//   gp_Ax1 回答"绕哪条线转"，gp_Ax2 回答"摆在哪、朝哪"，
	//   gp_Trsf 回答"怎么把一个已有的东西搬到新位置"。
	//   后面的 BRepPrimAPI_MakeCylinder(ax2, ...) 用 gp_Ax2 定位，
	//   BRepPrimAPI_MakeRevol(..., ax1, ...) 用 gp_Ax1 定回转轴，就是这两者的直接应用。
}
