#pragma once
/**
 * @file    line_and_face.cpp
 * @brief   案例 02：从点到线到面 —— TopoDS 拓扑 + BRepBuilderAPI 构造
 *
 * 案例目标：
 *   1. 分清"几何"（gp_Pnt / Geom_Curve）和"拓扑"（TopoDS_Vertex / Edge / Wire / Face）；
 *   2. 会用 MakeEdge 造直线边、圆弧边、整圆边，并读回它的参数域；
 *   3. 会用 MakeWire 把边拼成环，知道拼不上时怎么判断；
 *   4. 会用 MakeFace 把环围成面，含带洞面，并能测面积、取法向。
 *
 * 说明：
 *   gp_* 是参数，Geom_* 是几何（曲线/曲面），TopoDS_* 是拓扑（带连接关系的形状）。
 *   本案例只造到"面"，成了实体留给案例 03（MakePrism / MakeRevol）。
 *   产物：控制台输出，不写文件。
 */

#include <iostream>
#include <gp_Pnt.hxx>

#include <TopoDS_Vertex.hxx>
#include <TopAbs_ShapeEnum.hxx>

#include <BRepBuilderAPI_MakeVertex.hxx>

#include <BRep_Tool.hxx>
namespace
{
	const char* lfShapeTypeName(TopAbs_ShapeEnum t)
	{
		switch (t)
		{
		case TopAbs_COMPOUND:   return "COMPOUND (复合体)";
		case TopAbs_COMPSOLID:  return "COMPSOLID";
		case TopAbs_SOLID:      return "VERTEX （实体）";
		case TopAbs_SHELL:      return "VERTEX （壳，面拼成）";
		case TopAbs_FACE:       return "FACE （面，线框围成）";
		case TopAbs_WIRE:       return "WIRE （线框）";
		case TopAbs_EDGE:		return "EDGE （边，1维）";
		case TopAbs_VERTEX:		return "VERTEX （顶点，0维）";
		case TopAbs_SHAPE:		return "SHAPE";
		default:
			break;
		}
	}
	void lfPrintPnt(const char* tag, const gp_Pnt& p)
	{
		std::cout << tag << " = (" << p.X() << ", " << p.Y() << ", " << p.Z() << ")" << std::endl;
	}
	static void line_and_face_Test()
	{
		// ==================== 0. 几何&拓扑 ====================
		std::cout << "0.几何与拓扑：" << std::endl;
		std::cout << "gp_Pnt / Geom_Circle 只描述形状，TopoDS_Edge / Wire / Face 才描述连接关系" << std::endl;
		// ==================== 1. 点->顶点 ====================
		gp_Pnt p1(0, 0, 0);
		gp_Pnt p2(100, 0, 0);
		gp_Pnt p3(100, 80, 0);
		gp_Pnt p4(0, 80, 0);
		TopoDS_Vertex vtx1 = BRepBuilderAPI_MakeVertex(p1);   // 顶点：几何上就是一个点，但它是"拓扑元素"
		std::cout << "\n1. 顶点 TopoDS_Vertex：\n"<< "   ShapeType() = " << lfShapeTypeName(vtx1.ShapeType()) << std::endl;
		lfPrintPnt("   BRep_Tool::Pnt(vtx1) 取回坐标", BRep_Tool::Pnt(vtx1));
	}
}