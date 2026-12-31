#pragma once
/**
 * @file    face_to_solid.cpp
 * @brief   案例 03：从面到实体 —— 拉伸、旋转、封闭壳 + 实体属性
 *
 * 案例目标：
 *   1. 分清"面"（FACE）和"实体"（SOLID）：实体是被一圈封闭壳围起来的体积；
 *   2. 会用 MakePrism 把面沿向量拉伸成实体（拉伸体）；
 *   3. 会用 MakeRevol 把面绕轴旋转成实体（回转体），知道角度是弧度制；
 *   4. 会用 MakeSolid 把一个封闭壳封成实体；
 *   5. 会用 BRepGProp 统一取体积/重心，会遍历实体里的子形状。
 *
 * 说明：
 *   案例 02 只造到"面"，本案例把面往上抬一层变成"实体"。
 *   实体 = 封闭壳围成的体积，这是后面布尔运算、抽壳、倒角的共同前提。
 *   产物：控制台输出，不写文件。
 */
#include <tutorialEnums.h>

#include <TopoDS_Shape.hxx>

#include <BRepGProp.hxx>

#include <GProp_GProps.hxx>

namespace
{
    // 打印一个形状的体积与重心：BRepGProp 是"体积/面积/长度"的统一入口
    void fsPrintVolume(const char* tag, const TopoDS_Shape& s)
    {
        GProp_GProps props;
        BRepGProp::VolumeProperties(s, props);
        std::cout << tag << "\n"
            << "      体积 = " << props.Mass() << "\n"
            << "      重心 = (" << props.CentreOfMass().X() << ", "
            << props.CentreOfMass().Y() << ", "
            << props.CentreOfMass().Z() << ")" << std::endl;
    }
}

static void face_to_solid_Test()
{
    const double PI = 3.14159265358979323846;
}