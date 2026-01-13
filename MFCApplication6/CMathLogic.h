#pragma once
#include <afxwin.h>   // CPoint, CString

struct tri {
	CPoint p1;
	CPoint p2;
	CPoint p3;
};

struct DPoint
{
	double x;
	double y;
};

struct triD {
	DPoint p1;
	DPoint p2;
	DPoint p3;
};

class CMathLogic
{
public:
	static CString Func1(CPoint p1, CPoint p2);
	static CString Func2(CPoint p1, CPoint p2, CPoint p3, CPoint& hp);
	static CString Func3(CPoint p1, CPoint p2, CPoint p3);
	static CPoint RotatePointCW(CPoint p, CPoint center, double deg, DPoint* outD = nullptr);
	tri MakeNewTri(CPoint mp, CPoint p1, CPoint p2, CPoint p3, int c, triD* outTriD = nullptr);

private:
	static long long GCDll(long long a, long long b);
	static void ReduceFrac(long long& n, long long& d);
	static CString FracStr(long long n, long long d);

};
