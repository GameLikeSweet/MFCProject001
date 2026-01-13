#include "stdafx.h"
#include "CMathLogic.h"
#include <cmath>      // std::lround

long long CMathLogic::GCDll(long long a, long long b)
{
	if (a < 0) a = -a;
	if (b < 0) b = -b;
	while (b != 0)
	{
		long long t = a % b;
		a = b;
		b = t;
	}
	return (a == 0) ? 1 : a;
}

void CMathLogic::ReduceFrac(long long& n, long long& d)
{
	if (d < 0) { d = -d; n = -n; } 
	if (n == 0) { d = 1; return; }

	long long g = GCDll(n, d);
	n /= g;
	d /= g;
}

CString CMathLogic::FracStr(long long n, long long d)
{
	ReduceFrac(n, d);
	CString out;
	if (d == 1) out.Format(_T("%lld"), n);
	else        out.Format(_T("%lld/%lld"), n, d);
	return out;
}


CString CMathLogic::Func1(CPoint p1, CPoint p2)
{
	CString s;

	if (p1 == p2)
		return _T("대상이 점 입니다");

	long long dx = (long long)p2.x - (long long)p1.x;
	long long dy = (long long)p2.y - (long long)p1.y;

	if (dx == 0)
	{
		s.Format(_T("직선: x = %d (수직선)"), p1.x);
		return s;
	}

	if (dy == 0)
	{
		s.Format(_T("직선: y = %d (수평선)"), p1.y);
		return s;
	}

	if (dx < 0) { dx = -dx; dy = -dy; }

	long long aN = dy, aD = dx;
	ReduceFrac(aN, aD);

	long long bN = (long long)p1.y * dx - (long long)dy * (long long)p1.x;
	long long bD = dx;
	ReduceFrac(bN, bD);

	CString aStr = FracStr(aN, aD);

	if (bN == 0)
		s.Format(_T("직선: y = (%s)x"), aStr.GetString());
	else if (bN > 0)
		s.Format(_T("직선: y = (%s)x + (%s)"), aStr.GetString(), FracStr(bN, bD).GetString());
	else
		s.Format(_T("직선: y = (%s)x - (%s)"), aStr.GetString(), FracStr(-bN, bD).GetString());

	return s;
}

CString CMathLogic::Func2(CPoint p1, CPoint p2, CPoint p3, CPoint& hp)
{
	hp = CPoint(0, 0);

	if (p1 == p2)
		return _T("err");

	long long dx = (long long)p2.x - (long long)p1.x;
	long long dy = (long long)p2.y - (long long)p1.y;

	long long num = ((long long)p3.x - (long long)p1.x) * dx
		+ ((long long)p3.y - (long long)p1.y) * dy;

	long long den = dx * dx + dy * dy;

	double xh = (double)p1.x + (double)dx * (double)num / (double)den;
	double yh = (double)p1.y + (double)dy * (double)num / (double)den;

	hp.x = (int)std::lround(xh);
	hp.y = (int)std::lround(yh);

	CString s;
	s.Format(_T("H=(%.3f,%.3f) -> (%d,%d)"), xh, yh, hp.x, hp.y);
	return s;
}


CString CMathLogic::Func3(CPoint p1, CPoint p2, CPoint p3)
{
	long long dx = (long long)p2.x - p1.x;
	long long dy = (long long)p2.y - p1.y;

	if (dx == 0 && dy == 0)
		return _T("invalid"); // p1==p2

	// dx*x + dy*y + c = 0
	long long c = -(dx * (long long)p3.x + dy * (long long)p3.y);

	auto gcdll = [](long long a, long long b) {
		if (a < 0) a = -a;
		if (b < 0) b = -b;
		while (b) { long long t = a % b; a = b; b = t; }
		return a;
	};

	long long g = gcdll(dx, dy);
	g = gcdll(g, c);
	if (g > 1) { dx /= g; dy /= g; c /= g; }

	// Normalize sign (keep leading positive if possible)
	if (dx < 0 || (dx == 0 && dy < 0)) { dx = -dx; dy = -dy; c = -c; }

	CString s;
	s.Format(_T("%lldx + %lldy + %lld = 0"), dx, dy, c);
	return s;
}

CPoint CMathLogic::RotatePointCW(CPoint p, CPoint center, double deg, DPoint* outD)
{
	constexpr double PI = 3.14159265358979323846;
	const double rad = deg * PI / 180.0;

	const double dx = (double)p.x - (double)center.x;
	const double dy = (double)p.y - (double)center.y;

	const double cs = std::cos(rad);
	const double sn = std::sin(rad);

	const double rx = (double)center.x + dx * cs + dy * sn;
	const double ry = (double)center.y - dx * sn + dy * cs;

	if (outD) {
		outD->x = rx;
		outD->y = ry;
	}

	return CPoint((int)std::lround(rx), (int)std::lround(ry));
}

tri CMathLogic::MakeNewTri(CPoint mp, CPoint p1, CPoint p2, CPoint p3, int c, triD* outTriD)
{
	tri out;

	DPoint d1{}, d2{}, d3{};
	out.p1 = RotatePointCW(p1, mp, (double)c, outTriD ? &d1 : nullptr);
	out.p2 = RotatePointCW(p2, mp, (double)c, outTriD ? &d2 : nullptr);
	out.p3 = RotatePointCW(p3, mp, (double)c, outTriD ? &d3 : nullptr);

	if (outTriD) {
		outTriD->p1 = d1;
		outTriD->p2 = d2;
		outTriD->p3 = d3;
	}

	return out;
}