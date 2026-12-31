# OCCT 教程（OpenCASCADE 7.7.0）

本项目是 OpenCASCADE（OCCT 7.7.0）的入门教程，通过一系列独立案例，从最基础的 `gp_*` 参数类开始，逐步过渡到拓扑、几何与实体建模。

- **环境**：OpenCASCADE 7.7.0，Visual Studio 2022（v143，C++17）
- **主入口**：`OCCT-7.7.0.cpp`，通过 `#include <example/xxx.cpp>` 切换当前案例
- **约定**：每个案例一个独立文件，函数命名 `xxx_Test()`，由 `main()` 单独调用

## Tutorials

### gp 基础族 —— 点、向量、方向、轴、坐标系、变换

对应文件：`example/gp_and_axis.cpp`

**案例目标**

1. 分清 `gp_Pnt` / `gp_Vec` / `gp_Dir` 三者的语义差别（最容易混的地方）；
2. 会用 `gp_Ax1` 描述"一条轴线"，用 `gp_Ax2` 描述"一个坐标系"；
3. 会用 `gp_Trsf` 移动一个点，也会用它移动一个坐标系。

> 说明：`gp_*` 是"参数"，本身不产生几何，所以本案例以控制台打印为主，每条结论都能从输出里直接看到。

#### 1. 点 `gp_Pnt`

- 点只表示位置，没有方向、没有大小。
- `Distance()` 直接给出两点欧氏距离。
- `Translated()` 返回"一个新的点"，原对象不会被修改。

```cpp
gp_Pnt point1(0, 0, 0);
gp_Pnt point3 = point1.Translated(gp_Vec(1, 2, 3)); // point3 是新点，point1 不变
```

#### 2. 向量 `gp_Vec`

- 自由向量：既有方向也有长度，构造时**不会**归一化。
- `gp_Vec(p1, p2)` = 终点 − 起点，长度等于两点距离。
- `Dot()` 点乘判断是否垂直，`Crossed()` 叉乘求法向（放样、面法向都要用）。
- `IsEqual()` 带容差比较：浮点数不能直接用 `==`，需传长度容差与角度容差。

```cpp
gp_Vec v1(0, 1, 0);
gp_Vec v2(3, 0, 0);
double dot = v2.Dot(v1);          // 0，说明垂直
gp_Vec cross = v2.Crossed(v1);    // (0,0,3)
bool same = v1.IsEqual(gp_Vec(0,1,0), Precision::Confusion(), Precision::Angular());
```

#### 3. 方向 `gp_Dir`

- 只表示方向，构造时**自动归一化**，没有"长度"概念。
- 与 `gp_Vec` 可互相转换，转成 `gp_Vec` 后长度变为 1。
- **坑**：方向不能是零向量，传 `(0,0,0)` 会抛 `Standard_ConstructionError`，调用方需能接住该异常。

```cpp
gp_Dir d(0, 5, 0);          // 内部被压成 (0,1,0)
try { gp_Dir bad(0,0,0); }  // 抛异常
catch (const Standard_ConstructionError&) { /* ... */ }
```

#### 4. 轴 `gp_Ax1`

- 轴 = 一个点 + 一个方向，描述一条**无限长直线**。
- 典型用途：旋转轴（`BRepPrimAPI_MakeRevol`）、镜像轴、对称轴。
- 第二个参数是 `gp_Dir` 而非 `gp_Vec`：`gp_Ax1(p, gp_Vec(...))` 能编译是因为存在隐式转换，但语义上轴方向必须是单位方向，建议直接写 `gp_Dir`。

```cpp
gp_Ax1 axis(point1, gp_Dir(0, 1, 0)); // 过 point1、沿 +Y 的轴线
```

#### 5. 坐标系 `gp_Ax2`

- `gp_Ax2` = 原点 + 主方向(Z) + X 参考方向。
- 只给两个方向即可：Y 由右手定则 `Y = Z × X` 自动推出，不是显式给出的。
- 这就是 `MakeCylinder` / `MakeBox` 只需要一个 `gp_Ax2` 就能把形状"摆好"的原因。

```cpp
gp_Ax2 axis2(point1, gp_Dir(0,0,1), gp_Dir(1,0,0)); // 原点、主轴 +Z、X 参考 +X
```

#### 6. `gp_Trsf`：移动一个点

- `gp_Trsf` 是"变换"，可理解为 4x4 矩阵的封装，不作用于对象时什么也不改。
- `SetTranslation()` 平移、`SetRotation()` 旋转。
- **坑**：`SetRotation` 的角度单位是**弧度**，不是度。
- 组合顺序 `trsf = A * B` 表示"先做 B，再做 A"（与矩阵乘法一致，左边后作用）。

```cpp
gp_Trsf shift; shift.SetTranslation(gp_Vec(10, 0, 0));
gp_Trsf rotZ;  rotZ.SetRotation(gp_Ax1(gp_Pnt(0,0,0), gp_Dir(0,0,1)), 90.0 * PI / 180.0);
gp_Pnt p = point2.Transformed(shift * rotZ); // 先转后移
```

#### 7. `gp_Trsf`：移动一个坐标系

- `gp_Ax2` 用 `Transform()` 变换，它**原地修改**（无返回值），需先复制再动。
- 纯平移只改原点，三个方向不变；纯旋转会改变方向。
- 平移 + 旋转一起，就是"摆放一个零件"的完整表达：位置 + 朝向。

```cpp
gp_Trsf full = shift * rotY;
gp_Ax2 axMoved = axis2;
axMoved.Transform(full); // 先绕 Y 转 90°，再平移 (10,0,0)
```

#### 小结

- `gp_Ax1` 回答"绕哪条线转"；
- `gp_Ax2` 回答"摆在哪、朝哪"；
- `gp_Trsf` 回答"怎么把一个已有的东西搬到新位置"。

后面 `BRepPrimAPI_MakeCylinder(ax2, ...)` 用 `gp_Ax2` 定位，`BRepPrimAPI_MakeRevol(..., ax1, ...)` 用 `gp_Ax1` 定回转轴，就是这两者的直接应用。

## Example

（待补充：后续添加相关绘制案例）
