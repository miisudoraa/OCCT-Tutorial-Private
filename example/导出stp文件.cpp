#pragma
#include <BRepPrimAPI_MakeSphere.hxx>
#include <gp_Ax2.hxx>
#include <STEPControl_Writer.hxx>
#include <STEPControl_StepModelType.hxx>
#include <Interface_Static.hxx>
#include <IFSelect_ReturnStatus.hxx>
#include <iostream>
#include <string>
//导出step文件
static void exportStepFile()
{
	std::string stepPath = "C:\\Users\\wwwnu\\project\\c++s\\OCCT-7.7.0\\OCCT-7.7.0\\exampleCache\\exportSTP.stp";
	Interface_Static::SetCVal("write.step.schema", "AP214");
	TopoDS_Shape shape = BRepPrimAPI_MakeSphere(gp_Ax2(gp_Pnt(0, 0, 0), gp_Dir(0, 0, 1)), 50.0).Shape();// 球心 朝向 半径
	STEPControl_Writer writer;//需要颜色/名称/装配结构STEPCAControl_Writer
	if (!writer.Transfer(shape, STEPControl_AsIs))
	{
		std::cout << "Transfer failed" << std::endl;
	}
	IFSelect_ReturnStatus stat = writer.Write(stepPath.c_str());
	if (stat != IFSelect_RetDone)
	{
		std::cout << "STEP Write failed:" << stat << std::endl;
	}
	return;
}
