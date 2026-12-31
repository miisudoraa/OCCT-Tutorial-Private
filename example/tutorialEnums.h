#pragma once
#include <TopAbs_ShapeEnum.hxx>
static const char* lfShapeTypeName(TopAbs_ShapeEnum t)
{
	switch (t)
	{
	case TopAbs_COMPOUND:   return "COMPOUND (复合体)";
	case TopAbs_COMPSOLID:  return "COMPSOLID";
	case TopAbs_SOLID:      return "SOLID （实体）";
	case TopAbs_SHELL:      return "SHELL （壳，面拼成）";
	case TopAbs_FACE:       return "FACE （面，线框围成）";
	case TopAbs_WIRE:       return "WIRE （线框）";
	case TopAbs_EDGE:		return "EDGE （边，1维）";
	case TopAbs_VERTEX:		return "VERTEX （顶点，0维）";
	case TopAbs_SHAPE:		return "SHAPE";
	default:
		break;
	}
}