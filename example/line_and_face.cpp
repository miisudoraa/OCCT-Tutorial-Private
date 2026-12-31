#pragma once
/**
 * @file    line_and_face.cpp
 * @brief   案例 02：从点到线到面 —— TopoDS 拓扑 + BRepBuilderAPI 构造
 *
 * 案例目标：
 *   1. 分清"几何"（gp_Pnt / Geom_Curve）和"拓扑"（TopoDS_Vertex / Edge / Wire / Face）；
 *   2. 会用 MakeEdge 造直线边、圆弧边、整圆边，并读回它的参数域；
 *   3. 会用 MakeWire 把边拼成线框，知道拼不上时怎么判断；
 *   4. 会用 MakeFace 把线框围成面，含带洞面，并能测面积、取法向。
 *
 * 说明：
 *   gp_* 是参数，Geom_* 是几何（曲线/曲面），TopoDS_* 是拓扑（带连接关系的形状）。
 *   本案例只造到"面"，成了实体留给案例 03（MakePrism / MakeRevol）。
 *   产物：控制台输出，不写文件。
 */

#include <iostream>
#include <gp_Pnt.hxx>

#include <TopoDS_Vertex.hxx>
#include <TopoDS_Edge.hxx>
#include <TopoDS.hxx>
#include <TopExp.hxx>//迭代器
#include <TopoDS_Wire.hxx>
#include <TopoDS_Face.hxx>
#include <TopExp_Explorer.hxx>

#include <BRepBuilderAPI_MakeVertex.hxx>
#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeWire.hxx>
#include <BRepBuilderAPI_MakePolygon.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepGProp.hxx>
#include <BRepAdaptor_Surface.hxx>

#include <BRep_Tool.hxx>
#include <BRepTools.hxx>

#include <GC_MakeArcOfCircle.hxx>
#include <Geom_Circle.hxx>
#include <GProp_GProps.hxx>
#include <tutorialEnums.h>
namespace
{
	void lfPrintPnt(const char* tag, const gp_Pnt& p)
	{
		std::cout << tag << " = (" << p.X() << ", " << p.Y() << ", " << p.Z() << ")" << std::endl;
	}
	// 打印一条边：两个端点 + 底层几何曲线的参数区间
	void lfPrintEdge(const char* tag, const TopoDS_Edge& e)
	{
		const gp_Pnt pf = BRep_Tool::Pnt(TopExp::FirstVertex(e));
		const gp_Pnt pl = BRep_Tool::Pnt(TopExp::LastVertex(e));
		Standard_Real first = 0.0, last = 0.0;
		Handle(Geom_Curve) curve = BRep_Tool::Curve(e, first, last);

		std::cout << tag << "\n"
			<< "      首点 = (" << pf.X() << ", " << pf.Y() << ", " << pf.Z() << ")"
			<< "，末点 = (" << pl.X() << ", " << pl.Y() << ", " << pl.Z() << ")\n"
			<< "      底层曲线 = " << (curve.IsNull() ? "退化边(无几何)" : curve->DynamicType()->Name())
			<< "，参数域 = [" << first << ", " << last << "]"
			<< "，方向 = " << (e.Orientation() == TopAbs_FORWARD ? "FORWARD" : "REVERSED") << std::endl;
	}
	// 线框是否首尾闭合：比较首末顶点的距离，比直接信 Closed() 标志更直观
	bool lfIsClosedWire(const TopoDS_Wire& w)
	{
		TopoDS_Vertex vFirst, vLast;
		TopExp::Vertices(w, vFirst, vLast);
		if (vFirst.IsNull() || vLast.IsNull())
			return false;
		return BRep_Tool::Pnt(vFirst).Distance(BRep_Tool::Pnt(vLast)) < Precision::Confusion();
	}
}
static void line_and_face_Test()
{
	// ==================== 0. 几何&拓扑 ====================
	std::cout << "0.几何与拓扑：" << std::endl;
	std::cout << "gp_Pnt / Geom_Circle 只描述几何，TopoDS_Edge / Wire / Face 才描述连接关系" << std::endl;
	// ==================== 1. 点->顶点 ====================
	gp_Pnt p1(0, 0, 0);
	gp_Pnt p2(100, 0, 0);
	gp_Pnt p3(100, 80, 0);
	gp_Pnt p4(0, 80, 0);
	TopoDS_Vertex vtx1 = BRepBuilderAPI_MakeVertex(p1);   // 顶点：几何上就是一个点，但它是"拓扑元素"
	std::cout << "\n1. 顶点 TopoDS_Vertex：\n" << "   ShapeType() = " << lfShapeTypeName(vtx1.ShapeType()) << std::endl;
	lfPrintPnt("   BRep_Tool::Pnt(vtx1) 取回坐标", BRep_Tool::Pnt(vtx1));
	// ==================== 2. 边 TopoDS_Edge ====================
	// 2.1 两点直线边
	TopoDS_Edge edgeLine = BRepBuilderAPI_MakeEdge(p1, p2);
	// 2.2 圆弧边
	GC_MakeArcOfCircle arcMaker(gp_Pnt(100.0, 0.0, 0.0), gp_Pnt(150.0, 50.0, 0.0), gp_Pnt(100.0, 100.0, 0.0));//三点定弧，返回trimmedCurve
	TopoDS_Edge edgeArc = BRepBuilderAPI_MakeEdge(arcMaker.Value());
	// 2.3 整圆边：先有 Geom_Circle（几何），再包成 Edge（拓扑）
	Handle(Geom_Circle) circle = new Geom_Circle(gp_Ax2(gp_Pnt(0.0, 0.0, 0.0), gp_Dir(0.0, 0.0, 1.0)), 40.0);//坐标系+半径
	TopoDS_Edge edgeCircle = BRepBuilderAPI_MakeEdge(circle);
	std::cout << "\n2. 边 TopoDS_Edge：" << std::endl;
	lfPrintEdge("   两点直线边", edgeLine);
	lfPrintEdge("   三点圆弧边", edgeArc);
	lfPrintEdge("   整圆边", edgeCircle);
	// 边的方向：同一条边反过来用，几何不变，拓扑方向变。后面拼线框、定面法向都受影响。
	TopoDS_Edge edgeReversed = TopoDS::Edge(edgeLine.Reversed());
	std::cout << "   同一条边取反向：" << (edgeReversed.Orientation() == TopAbs_REVERSED ? "REVERSED（几何不变，首末点语义对调）" : "FORWARD") << std::endl;
	// ==================== 3. 线框 TopoDS_Wire ====================
	// 线框就是"连续的一串边"。矩形 = 4 条直线边按顺序拼起来，方向要一致。
	BRepBuilderAPI_MakeWire mkRect;
	mkRect.Add(edgeLine);                             // p1 -> p2
	mkRect.Add(BRepBuilderAPI_MakeEdge(p2, p3));           // p2 -> p3
	mkRect.Add(BRepBuilderAPI_MakeEdge(p3, p4));           // p3 -> p4
	mkRect.Add(BRepBuilderAPI_MakeEdge(p4, p1));           // p4 -> p1，回到起点才闭合
	if (!mkRect.IsDone())
	{
		std::cout << "\n3. 线框构造成立失败，错误码 = " << static_cast<int>(mkRect.Error()) << std::endl;
		return;
	}
	TopoDS_Wire rectWire = mkRect.Wire();
	std::cout << "\n3. 线框 TopoDS_Wire：\n"
		<< "   ShapeType() = " << lfShapeTypeName(rectWire.ShapeType()) << "\n"
		<< "   是否闭合 = " << std::boolalpha << lfIsClosedWire(rectWire) << std::noboolalpha << std::endl;
	// 坑：边不相接时 Add 不会抛异常，只会让整条线框构造失败。
	// BRepBuilderAPI_MakeWire::Error() 里 DisconnectedWire 就是"上一段没接上"。
	BRepBuilderAPI_MakeWire mkBad;
	mkBad.Add(BRepBuilderAPI_MakeEdge(gp_Pnt(0.0, 0.0, 0.0), gp_Pnt(10.0, 0.0, 0.0)));
	mkBad.Add(BRepBuilderAPI_MakeEdge(gp_Pnt(50.0, 0.0, 0.0), gp_Pnt(60.0, 0.0, 0.0)));  // 中间断了 40
	std::cout << "   故意断开的一段：IsDone() = " << std::boolalpha << mkBad.IsDone() << std::noboolalpha << "，Error() = " << static_cast<int>(mkBad.Error()) << "（2 = DisconnectedWire）" << std::endl;
	// 捷径：MakePolygon 就是"按顺序 Add 点 + 自动 Close"的语法糖，等价于上面 4 句，但是容错行为不同
	BRepBuilderAPI_MakePolygon poly;
	poly.Add(p1);
	poly.Add(p2);
	poly.Add(p3);
	poly.Add(p4);
	poly.Close();
	std::cout << "   MakePolygon 拼出的线框闭合？ = " << std::boolalpha << lfIsClosedWire(poly.Wire()) << std::noboolalpha << std::endl;
	// ==================== 4. 面 TopoDS_Face ====================
	// 面 = 一个曲面 + 一圈封闭线框。只传 wire 时默认找平面承载；非共面 wire 不一定失败，OCCT 可能仍构造出面，需结合 Error() 判断。NotPlanar 是“找不到合适平面”时的错误码，不是“非共面必报”。
	BRepBuilderAPI_MakeFace mkFace(rectWire);
	if (!mkFace.IsDone())
	{
		std::cout << "\n4. 面构造失败，错误码 = " << static_cast<int>(mkFace.Error()) << std::endl;
		return;
	}
	TopoDS_Face rectFace = mkFace.Face();

	std::cout << "\n4. 面 TopoDS_Face：\n" << "   ShapeType() = " << lfShapeTypeName(rectFace.ShapeType()) << std::endl;
	// 面积：BRepGProp 是通用的几何属性工具（面积/长度/体积/重心都用它）
	GProp_GProps props;
	BRepGProp::SurfaceProperties(rectFace, props);
	std::cout << "   面积 = " << props.Mass() << "（100 x 80 应为 8000）\n" << "   重心 = (" << props.CentreOfMass().X() << ", " << props.CentreOfMass().Y() << ", " << props.CentreOfMass().Z() << ")" << std::endl;
	// 坑：OnlyPlane = true 表示要求结果曲面是平面；找不到合适平面时才会失败，不是对 wire 做严格共面校验
	BRepBuilderAPI_MakeWire mkSkew;
	mkSkew.Add(BRepBuilderAPI_MakeEdge(gp_Pnt(0.0, 0.0, 0.0), gp_Pnt(10.0, 0.0, 0.0)));
	mkSkew.Add(BRepBuilderAPI_MakeEdge(gp_Pnt(10.0, 0.0, 0.0), gp_Pnt(10.0, 10.0, 5.0))); 
	mkSkew.Add(BRepBuilderAPI_MakeEdge(gp_Pnt(10.0, 10.0, 5.0), gp_Pnt(0.0, 0.0, 0.0)));
	BRepBuilderAPI_MakeFace mkSkewFace(mkSkew.Wire(), Standard_True); //如果 OnlyPlane 为 true，计算出的曲面将是平面
	std::cout << "   非平面线框造面：IsDone() = " << std::boolalpha << mkSkewFace.IsDone() << std::noboolalpha
		<< "，Error() = " << static_cast<int>(mkSkewFace.Error()) << "（= FaceDone）" << std::endl;//错误码s实际为0
	//makeFace允许是曲面 
	// ==================== 5. 面的参数域与法向 ====================
	// 面自己带一套 (u,v) 参数域。要知道"面的范围"和"某点法向"，都得走参数域。
	Standard_Real uMin = 0.0, uMax = 0.0, vMin = 0.0, vMax = 0.0;
	BRepTools::UVBounds(rectFace, uMin, uMax, vMin, vMax);

	BRepAdaptor_Surface surf(rectFace);
	gp_Pnt midPnt;
	gp_Vec du, dv;
	surf.D1((uMin + uMax) / 2.0, (vMin + vMax) / 2.0, midPnt, du, dv);   // 一阶导 → 在曲面中点处求对曲面方程S(u,v)求偏导，两个切向做叉积
	gp_Vec normal = du.Crossed(dv);                                      // 法向 = du x dv
	normal.Normalize();

	std::cout << "\n5. 面的参数域与法向：\n"
		<< "   UVBounds = [" << uMin << ", " << uMax << "] x [" << vMin << ", " << vMax << "]\n"
		<< "   参数中点处的点 = (" << midPnt.X() << ", " << midPnt.Y() << ", " << midPnt.Z() << ")\n"
		<< "   法向 = (" << normal.X() << ", " << normal.Y() << ", " << normal.Z() << ")\n"
		<< "   du × dv 反映的是曲面参数化方向，不随 wire 朝向变化；面法向还要结合 face.Orientation() 判断，REVERSED 时需取反" << std::endl;
	// ==================== 6. 拓扑是一棵树 ====================
	// TopoDS_Shape 内部是共享的子形状表，用 TopExp_Explorer 可以一层层往下数。
	int edgeCount = 0, vertexCount = 0;
	//TopExp_Explorer遍历组成引用，rectface由一个线框形成，线框由四条边形成，每条边是两个点构成，所以遍历子形状是4条边8个点
	for (TopExp_Explorer ex(rectFace, TopAbs_EDGE); ex.More(); ex.Next())
		++edgeCount;
	for (TopExp_Explorer ex(rectFace, TopAbs_VERTEX); ex.More(); ex.Next())
		++vertexCount;

	std::cout << "\n6. 遍历拓扑：\n"
		<< "   矩形面里的边数 = " << edgeCount << "，顶点数 = " << vertexCount << "\n"
		<< "   （这是后面做倒角、抽壳、干涉检查时\"取子形状\"的统一入口）" << std::endl;
}