// painterview.cpp: implementation of the cpainterview class
//

#include "stdafx.h"
#include "Painter.h"

#include "PainterDoc.h"
#include "PainterView.h"
#include "Shapes.h"
#include "Savebmp.h"
#include "Global.h"
#include "LabResources.h"
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// cpainterview

IMPLEMENT_DYNCREATE(CPainterView, CScrollView)

BEGIN_MESSAGE_MAP(CPainterView, CScrollView)
	//{{AFX_MSG_MAP(CPainterView)
	ON_WM_LBUTTONDOWN()
	ON_WM_ERASEBKGND()
	ON_COMMAND(ID_EDIT_ADDSHAPE_POINT, OnEditAddshapePoint)
	ON_COMMAND(ID_EDIT_ADDSHAPE_CIRCLE, OnEditAddshapeCircle)
	ON_COMMAND(ID_EDIT_ADDSHAPE_SQUARE, OnEditAddshapeSquare)
	ON_COMMAND(ID_EDIT_ADDSHAPE_ROUNDRECT, OnEditAddshapeRoundrect)
	ON_COMMAND(ID_EDIT_ADDSHAPE_ELLIPSE, OnEditAddshapeEllipse)
	ON_COMMAND(ID_EDIT_ADDSHAPE_STAR, OnEditAddshapeStar)
	ON_COMMAND(ID_EDIT_ADDSHAPE_SPLINE, OnEditAddshapeSpline)
	ON_COMMAND(ID_EDIT_ADDSHAPE_BITMAP, OnEditAddshapeBitmap)
	ON_COMMAND(ID_EDIT_APPLY_LAB_PATTERN, OnEditApplyLabPattern)
	ON_COMMAND(ID_EDIT_TRANSFORM_ROT_CW, OnEditTransformRotCw)
	ON_COMMAND(ID_EDIT_TRANSFORM_ROT_CCW, OnEditTransformRotCcw)
	ON_COMMAND(ID_EDIT_TRANSFORM_MOV_UP, OnEditTransformMovUp)
	ON_COMMAND(ID_EDIT_TRANSFORM_MOV_DOWN, OnEditTransformMovDown)
	ON_COMMAND(ID_EDIT_TRANSFORM_MOV_LEFT, OnEditTransformMovLeft)
	ON_COMMAND(ID_EDIT_TRANSFORM_MOV_RIGHT, OnEditTransformMovRight)
	ON_COMMAND(ID_EDIT_SELECT, OnEditSelect)
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_COMMAND(ID_EDIT_ADDSHAPE_POLYLINE, OnEditAddshapePolyline)
	ON_COMMAND(ID_EDIT_ADDSHAPE_POLYGON, OnEditAddshapePolygon)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_KEYDOWN()
	ON_WM_KEYUP()
	ON_COMMAND(ID_EDIT_CHANGEORDER_TOP, OnEditChangeorderTop)
	ON_COMMAND(ID_EDIT_CHANGEORDER_STEPUP, OnEditChangeorderStepup)
	ON_COMMAND(ID_EDIT_CHANGEORDER_STEPDOWN, OnEditChangeorderStepdown)
	ON_COMMAND(ID_EDIT_CHANGEORDER_BOTTOM, OnEditChangeorderBottom)
	ON_COMMAND(ID_EDIT_DELETE, OnEditDelete)
	ON_COMMAND(ID_EDIT_ADDSHAPE_SURFACE, OnEditAddshapeSurface)
	//}}AFX_MSG_MAP
	// standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CView::OnFilePrintPreview)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// cpainterview construction and destruction

CPainterView::CPainterView()
{
	// todo: initialize the view here
	m_CurOper=OP_NOOPER;
	m_nMyFlags=0;

	m_hcurCircle=AfxGetApp()->LoadCursor(IDC_CURSOR_CIRCLE);
	m_hcurSquare=AfxGetApp()->LoadCursor(IDC_CURSOR_SQUARE);
	m_hcurPolygon=AfxGetApp()->LoadCursor(IDC_CURSOR_POLYGON);
	m_hcurSurface=AfxGetApp()->LoadCursor(IDC_CURSOR_SURFACE);
}

CPainterView::~CPainterView()
{
}

BOOL CPainterView::PreCreateWindow(CREATESTRUCT& cs)
{
	// todo: change the window class or styles in the createstruct

	return CView::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// cpainterview drawing

void CPainterView::OnDraw(CDC* pDC)
{
	CPainterDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	// todo: add drawing for native data here
	
	// draw each shape in the document
	POSITION pos=NULL;
	CBasePoint* pShape=NULL;
	// start at the first shape
	if(pDoc->m_ShapesList.GetCount()>0)
		// get the first shape position
		pos=pDoc->m_ShapesList.GetHeadPosition(); 
	while(pos!=NULL)
	{
		// get the next shape
		pShape=pDoc->m_ShapesList.GetNext(pos);
		// draw the shape
		if(pShape!=NULL) pShape->Show(pDC);
	}
	// mark the selected shape
	if(m_CurOper==OP_SELECT)	MarkSelectedShape(pDC);
}

void CPainterView::DrawMoveLine(CPoint first_point, CPoint second_point)
{
	// get the client device context
	CClientDC dc(this);
	// prepare the device context
	OnPrepareDC(&dc); 	
	// set the drawing mode for the temporary line
	int OldMode=dc.SetROP2(R2_NOT);
	// draw the temporary line
    	dc.MoveTo(first_point);	dc.LineTo(second_point);
	// restore the previous drawing mode
	dc.SetROP2(OldMode);
}

/////////////////////////////////////////////////////////////////////////////
// cpainterview printing

BOOL CPainterView::OnPreparePrinting(CPrintInfo* pInfo)
{
	return DoPreparePrinting(pInfo);
}

void CPainterView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// todo: add print setup here
}

void CPainterView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// todo: add print cleanup here
}

/////////////////////////////////////////////////////////////////////////////
// cpainterview diagnostics

#ifdef _DEBUG
void CPainterView::AssertValid() const
{
	CView::AssertValid();
}

void CPainterView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CPainterDoc* CPainterView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CPainterDoc)));
	return (CPainterDoc*)m_pDocument;
}
#endif // end debug check

/////////////////////////////////////////////////////////////////////////////
// cpainterview message handlers

void CPainterView::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// get the document
	CPainterDoc *pDoc=GetDocument();
	CPoint	LogPoint=point;
	
	// get the device context
	CDC *pDC=GetDC();
	// prepare the device context
	OnPrepareDC(pDC); 
	
	// convert the point to logical coordinates
	pDC->DPtoLP(&LogPoint);
	// release the device context
	ReleaseDC(pDC);
	
	// store the current point
	m_CurMovePoint=m_FirstPoint=LogPoint;
	switch(m_CurOper)
	{
		case OP_LINE:
		case OP_SPLINE:
			// add the point to the current shape
			((CPolygon*)pDoc->m_ShapesList.GetTail())->m_PointsArray.Add(LogPoint);
			// redraw the view
			Invalidate();
		break;
		case OP_BITMAP:
		{
			CRasterImage* pImage = new CRasterImage(LogPoint.x, LogPoint.y);
			pDoc->m_ShapesList.AddTail(pImage);
			pDoc->m_pSelShape = pImage;
			pDoc->SetModifiedFlag();
			Invalidate();
		}
		break;
	}
	
	// let the base class handle the mouse event
	
	CScrollView::OnLButtonDown(nFlags, point);
}

void CPainterView::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// get the document
	CPainterDoc *pDoc=GetDocument();
	CPoint	LogPoint=point;
	
	// get the device context
	CDC *pDC=GetDC();
	// prepare the device context for drawing
	OnPrepareDC(pDC); 
	
	// convert the point to logical coordinates
	pDC->DPtoLP(&LogPoint);
	// release the device context
	ReleaseDC(pDC);
	switch(m_CurOper)
	{
	case OP_POINT:
	case OP_CIRCLE:
	case OP_SQUARE:
	case OP_SURFACE:
	case OP_ROUNDRECT:
	case OP_ELLIPSE:
	case OP_STAR:
		AddShape(m_CurOper, m_FirstPoint, LogPoint);
		// redraw the view
		Invalidate();
	break;
	case OP_SELECT:
		pDoc->SelectShape(LogPoint);
		// redraw the view
		Invalidate();
	break;
	}

	// let the base class handle the mouse event
	CScrollView::OnLButtonUp(nFlags, point);
}

void CPainterView::OnMouseMove(UINT nFlags, CPoint point) 
{
	// get the document
	CPainterDoc *pDoc=GetDocument();
	CPoint	LogPoint=point;
	
	// get the device context
	CDC *pDC=GetDC();
	// prepare the device context for drawing
	OnPrepareDC(pDC); 
	
	// convert the point to logical coordinates
	pDC->DPtoLP(&LogPoint);
	// release the device context
	ReleaseDC(pDC);
	
	switch(m_CurOper)
	{
		case OP_LINE:
		case OP_SPLINE:
			if(((CPolygon*)pDoc->m_ShapesList.GetTail())->
				m_PointsArray.GetSize()<=0) break;
			DrawMoveLine(m_FirstPoint, m_CurMovePoint);
			m_CurMovePoint=LogPoint;
			DrawMoveLine(m_FirstPoint, m_CurMovePoint);
		break;
		case OP_POINT:
		case OP_CIRCLE:
		case OP_SQUARE:
		case OP_SURFACE:
		case OP_ROUNDRECT:
		case OP_ELLIPSE:
		case OP_STAR:
			if(nFlags==MK_LBUTTON) DrawMoveLine(m_FirstPoint, m_CurMovePoint);
			m_CurMovePoint=LogPoint;
			if(nFlags==MK_LBUTTON) DrawMoveLine(m_FirstPoint, m_CurMovePoint);
		break;
		default:
			::SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hcurDefault);
	}
	CScrollView::OnMouseMove(nFlags, point);
}
void CPainterView::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	switch(m_CurOper)
	{
	case OP_LINE:
	case OP_SPLINE:
		m_CurOper=OP_NOOPER;
	break;
	}
	CScrollView::OnLButtonDblClk(nFlags, point);
}

void CPainterView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{
	// todo: update the scroll sizes for the document
	CPainterDoc *pDoc=GetDocument();
	CSize sizeTotal;
	sizeTotal.cx = pDoc->m_wSheet_Width;
	sizeTotal.cy = pDoc->m_wSheet_Height;
	SetScrollSizes(pDoc->m_wMap_Mode, sizeTotal);
	CScrollView::OnUpdate(pSender, lHint, pHint); 
}

void CPainterView::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo) 
{
	// prepare the scroll view device context
	CScrollView::OnPrepareDC(pDC, pInfo);
	// get the document
	CPainterDoc *pDoc=GetDocument();
	// place the sheet origin below the view origin
	CPoint OriginPoint(0, -pDoc->m_wSheet_Height);
	// convert the origin to device coordinates
	pDC->LPtoDP(&OriginPoint); 
	// set the viewport origin
	pDC->SetViewportOrg(OriginPoint);
	// clip drawing to the sheet bounds
	pDC->IntersectClipRect( 0,0, pDoc->m_wSheet_Width, pDoc->m_wSheet_Height);

}

BOOL CPainterView::OnEraseBkgnd(CDC* pDC) 
{
	// erase the view background
    BOOL Res=CScrollView::OnEraseBkgnd(pDC);
	// create a brush for the area outside the sheet
	CBrush br( GetSysColor( COLOR_GRAYTEXT ) ); 
	// fill the area outside the sheet
    FillOutsideRect( pDC, &br );
	return Res;
}


void CPainterView::AddShape(int shape, CPoint first_point, CPoint second_point) 
{
	CPainterDoc *pDoc=GetDocument();
	CBasePoint *pShape=NULL;
	// calculate the shape size
	int size=0;
	size=(int) floor( sqrt((double)(second_point.x-first_point.x)*(second_point.x-first_point.x)+
				(second_point.y-first_point.y)*(second_point.y-first_point.y)) +0.5);

	switch(shape)
	{
	case OP_LINE:
	break;
	case OP_POINT:
		// create a point
		pShape=new CBasePoint(second_point.x, second_point.y, 100);
		// set a light gray fill
		pShape->SetBrush(RGB(200,200,200));
	break;
	case OP_CIRCLE:
		// create a circle
		pShape=new CBasePoint(first_point.x, first_point.y, size);
		// set a wide black outline
		pShape->SetPen(RGB(0,0,0), 200, PS_GEOMETRIC);
		// set a gray fill
		pShape->SetBrush(RGB(100,100,100));
	break;
	case OP_SQUARE:
		// create a square
		pShape=new CSquare(first_point.x, first_point.y, size*2);
		// set a red outline
		pShape->SetPen(RGB(200,0,0), 100, PS_GEOMETRIC);
		// set a gray crosshatch fill
		pShape->SetBrush(RGB(100,100,100),0,HS_DIAGCROSS);
	break;
	case OP_SURFACE:
		// create a surface
		pShape=AddSurface(first_point, size);
	break;
	case OP_ROUNDRECT:
		// rounded rectangle shape
		pShape = new CRoundRect(first_point.x, first_point.y, (WORD)(abs(second_point.x - first_point.x) * 2), (WORD)(abs(second_point.y - first_point.y) * 2), 20);
		// blue pen for rounded rectangle
		pShape->SetPen(RGB(0, 0, 180), 100, PS_GEOMETRIC);
		// soft blue brush for rounded rectangle
		pShape->SetBrush(RGB(200, 230, 255));
	break;
	case OP_ELLIPSE:
		// ellipse shape
		pShape = new CEllipse(first_point.x, first_point.y, (WORD)abs(second_point.x - first_point.x), (WORD)abs(second_point.y - first_point.y));
		// magenta pen for ellipse
		pShape->SetPen(RGB(180, 0, 180), 100, PS_GEOMETRIC);
		// soft pink brush for ellipse
		pShape->SetBrush(RGB(255, 220, 255));
	break;
	case OP_STAR:
		{
			// create star polygon shape
			CPolygon* pPoly = new CPolygon();
			pPoly->SetPolygon(TRUE);
			// orange outline pen
			pPoly->SetPen(RGB(220, 120, 0), 80, PS_GEOMETRIC);
			// light yellow fill brush
			pPoly->SetBrush(RGB(255, 235, 160));
			int rOuter = size;
			if (rOuter < 10) rOuter = 50;
			int rInner = rOuter / 2;
			double angleStep = 3.14159265358979323846 / 5.0;
			for (int i = 0; i < 10; ++i)
			{
				double r = (i % 2 == 0) ? (double)rOuter : (double)rInner;
				double a = (double)i * angleStep - 3.14159265358979323846 / 2.0;
				CPoint pt((int)(first_point.x + r * cos(a) + 0.5), (int)(first_point.y + r * sin(a) + 0.5));
				pPoly->m_PointsArray.Add(pt);
			}
			pShape = pPoly;
		}
	break;
	}
	if(pShape!=NULL) // add the shape to the document
	{
		// add the shape to the list
		pDoc->m_ShapesList.AddTail(pShape);
		// select the new shape
		pDoc->m_pSelShape=pShape;
		// mark the document as modified
		pDoc->SetModifiedFlag();
	}
}

void CPainterView::OnEditAddshapePoint() 
{
	m_CurOper=OP_POINT;
	::SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hcurCircle);
}

void CPainterView::OnEditAddshapeCircle() 
{
	m_CurOper=OP_CIRCLE;
	::SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hcurCircle);
}

void CPainterView::OnEditAddshapeSquare() 
{
	m_CurOper=OP_SQUARE;
	::SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hcurSquare);
}

void CPainterView::OnEditAddshapeRoundrect() 
{
	// set rounded rectangle drawing operation
	m_CurOper=OP_ROUNDRECT;
	::SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hcurSquare);
}

void CPainterView::OnEditAddshapeEllipse() 
{
	// set ellipse drawing operation
	m_CurOper=OP_ELLIPSE;
	::SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hcurCircle);
}

void CPainterView::OnEditAddshapeStar() 
{
	// set star shape operation
	m_CurOper=OP_STAR;
	::SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hcurSquare);
}

void CPainterView::OnEditAddshapeSpline()
{
	CSpline* pSpline = new CSpline;
	pSpline->SetPen(RGB(0, 0, 180), 100, PS_GEOMETRIC);

	CPainterDoc* pDoc = GetDocument();
	pDoc->m_ShapesList.AddTail(pSpline);
	pDoc->m_pSelShape = pSpline;
	pDoc->SetModifiedFlag();

	m_CurOper = OP_SPLINE;
	::SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hcurPolygon);
}

void CPainterView::OnEditAddshapeBitmap()
{
	m_CurOper = OP_BITMAP;
}

void CPainterView::OnEditApplyLabPattern()
{
	CPainterDoc* pDoc = GetDocument();
	if(pDoc->m_pSelShape == NULL) return;

	pDoc->m_pSelShape->SetBrush(RGB(255, 255, 255), LAB_CUSTOM_PATTERN_ID);
	pDoc->SetModifiedFlag();
	Invalidate();
}

void CPainterView::OnEditTransformRotCw() 
{
	CPainterDoc* pDoc = GetDocument();
	if (pDoc->m_pSelShape != NULL)
	{
		// rotate clockwise by 15 degrees
		double angle = -15.0 * 3.14159265358979323846 / 180.0;
		if (pDoc->m_pSelShape->IsKindOf(RUNTIME_CLASS(CPolygon)))
			((CPolygon*)pDoc->m_pSelShape)->TransformPosition(angle, 0, 0);
		else
			pDoc->m_pSelShape->Transform(CPoint(pDoc->m_pSelShape->x, pDoc->m_pSelShape->y), angle, 0, 0);
		pDoc->SetModifiedFlag();
		Invalidate();
	}
}

void CPainterView::OnEditTransformRotCcw() 
{
	CPainterDoc* pDoc = GetDocument();
	if (pDoc->m_pSelShape != NULL)
	{
		// rotate counter-clockwise by 15 degrees
		double angle = 15.0 * 3.14159265358979323846 / 180.0;
		if (pDoc->m_pSelShape->IsKindOf(RUNTIME_CLASS(CPolygon)))
			((CPolygon*)pDoc->m_pSelShape)->TransformPosition(angle, 0, 0);
		else
			pDoc->m_pSelShape->Transform(CPoint(pDoc->m_pSelShape->x, pDoc->m_pSelShape->y), angle, 0, 0);
		pDoc->SetModifiedFlag();
		Invalidate();
	}
}

void CPainterView::OnEditTransformMovUp() 
{
	CPainterDoc* pDoc = GetDocument();
	if (pDoc->m_pSelShape != NULL)
	{
		// translate shape upwards
		if (pDoc->m_pSelShape->IsKindOf(RUNTIME_CLASS(CPolygon)))
			((CPolygon*)pDoc->m_pSelShape)->TransformPosition(0.0, 0, 100);
		else
			pDoc->m_pSelShape->Transform(CPoint(pDoc->m_pSelShape->x, pDoc->m_pSelShape->y), 0.0, 0, 100);
		pDoc->SetModifiedFlag();
		Invalidate();
	}
}

void CPainterView::OnEditTransformMovDown() 
{
	CPainterDoc* pDoc = GetDocument();
	if (pDoc->m_pSelShape != NULL)
	{
		// translate shape downwards
		if (pDoc->m_pSelShape->IsKindOf(RUNTIME_CLASS(CPolygon)))
			((CPolygon*)pDoc->m_pSelShape)->TransformPosition(0.0, 0, -100);
		else
			pDoc->m_pSelShape->Transform(CPoint(pDoc->m_pSelShape->x, pDoc->m_pSelShape->y), 0.0, 0, -100);
		pDoc->SetModifiedFlag();
		Invalidate();
	}
}

void CPainterView::OnEditTransformMovLeft() 
{
	CPainterDoc* pDoc = GetDocument();
	if (pDoc->m_pSelShape != NULL)
	{
		// translate shape to the left
		if (pDoc->m_pSelShape->IsKindOf(RUNTIME_CLASS(CPolygon)))
			((CPolygon*)pDoc->m_pSelShape)->TransformPosition(0.0, -100, 0);
		else
			pDoc->m_pSelShape->Transform(CPoint(pDoc->m_pSelShape->x, pDoc->m_pSelShape->y), 0.0, -100, 0);
		pDoc->SetModifiedFlag();
		Invalidate();
	}
}

void CPainterView::OnEditTransformMovRight() 
{
	CPainterDoc* pDoc = GetDocument();
	if (pDoc->m_pSelShape != NULL)
	{
		// translate shape to the right
		if (pDoc->m_pSelShape->IsKindOf(RUNTIME_CLASS(CPolygon)))
			((CPolygon*)pDoc->m_pSelShape)->TransformPosition(0.0, 100, 0);
		else
			pDoc->m_pSelShape->Transform(CPoint(pDoc->m_pSelShape->x, pDoc->m_pSelShape->y), 0.0, 100, 0);
		pDoc->SetModifiedFlag();
		Invalidate();
	}
}

void CPainterView::OnEditAddshapePolyline() 
{
	CBasePoint *pShape=new CPolygon;
	// set a thin black outline
	pShape->SetPen(RGB(0,0,0), 50, PS_GEOMETRIC);
	
	CPainterDoc *pDoc=GetDocument();
	// add the shape to the list
	pDoc->m_ShapesList.AddTail(pShape);
	// select the new shape
	pDoc->m_pSelShape=pShape;
	// mark the document as modified
	pDoc->SetModifiedFlag();

	m_CurOper=OP_LINE;
	::SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hcurPolygon);
}

void CPainterView::OnEditAddshapePolygon() 
{
	CBasePoint *pShape=new CPolygon;
	// set a green fill
	pShape->SetBrush(RGB(0,100,0));
	// set a thin black outline
	pShape->SetPen(RGB(0,0,0), 50, PS_GEOMETRIC);

	// cast to cpolygon to set the polygon flag
	((CPolygon*)pShape)->SetPolygon(TRUE);

	CPainterDoc *pDoc=GetDocument();
	// add the shape to the list
	pDoc->m_ShapesList.AddTail(pShape);
	// select the new shape
	pDoc->m_pSelShape=pShape;
	// mark the document as modified
	pDoc->SetModifiedFlag();
	
	m_CurOper=OP_LINE;
	::SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hcurPolygon);
}

void CPainterView::OnEditAddshapeSurface() 
{
	m_CurOper=OP_SURFACE;
	::SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hcurSurface);
}

const int _GRID_DENSITY=30;
const int _LEVELS_DENSITY=5;
CBasePoint* CPainterView::AddSurface(CPoint first_point, int size)
{
	C3DShape *pShape=NULL;
	pShape=new C3DShape();
	
	// calculate the grid spacing
	double	dx=(double)size*2/_GRID_DENSITY,
			dy=(double)size*2/_GRID_DENSITY;
	// store the surface points
	POINT3D point3d[_GRID_DENSITY*_GRID_DENSITY];
	

	// create a 3d polygon for each grid row
	C3DPolygon *p3DPolygon=NULL;
	// create polygons along the y axis
	for(int i=0, j=0; i<_GRID_DENSITY; i++)
	{
		p3DPolygon=new C3DPolygon();
		for(j=0; j<_GRID_DENSITY; j++)
		{
			point3d[j*_GRID_DENSITY+i].x=first_point.x+dx*i - size;
			point3d[j*_GRID_DENSITY+i].y=first_point.y+dy*j - size;
			point3d[j*_GRID_DENSITY+i].z=ZFunction(	fabs(first_point.x-point3d[j*_GRID_DENSITY+i].x),
													fabs(first_point.y-point3d[j*_GRID_DENSITY+i].y));
			p3DPolygon->AddPoint(point3d[j*_GRID_DENSITY+i]);
		}
		pShape->AddPolygon(p3DPolygon);
	}
	double minz=point3d[0].z, maxz=point3d[0].z;
	// create polygons along the x axis
	for(int j=0; j<_GRID_DENSITY; j++)
	{
		p3DPolygon=new C3DPolygon();
		for(int i=0; i<_GRID_DENSITY; i++)
		{
			p3DPolygon->AddPoint(point3d[j*_GRID_DENSITY+i]);
			// update the minimum and maximum z values
			if(point3d[j*_GRID_DENSITY+i].z<minz) minz=point3d[j*_GRID_DENSITY+i].z; 
			if(point3d[j*_GRID_DENSITY+i].z>maxz) maxz=point3d[j*_GRID_DENSITY+i].z; 
		}
		pShape->AddPolygon(p3DPolygon);
	}

	// calculate the contour levels
	double l_step=(maxz-minz)/_LEVELS_DENSITY;
	int color_step=200/_LEVELS_DENSITY; // color step
	for(int i=0; i<_LEVELS_DENSITY; i++)
		AddRsection(pShape, point3d, _GRID_DENSITY, _GRID_DENSITY,
					minz + l_step/2 + l_step*i, RGB(0,0, 55+color_step*i));
			
	// project the surface onto the view
	pShape->MakeProjection();
	return pShape;
};


void CPainterView::OnEditSelect() 
{
	m_CurOper=OP_SELECT;
}

void CPainterView::MarkSelectedShape(CDC *pDC)
{
	CPainterDoc *pDoc=GetDocument();
	CRgn Rgn;
	if(pDoc->m_pSelShape==NULL) return;

	pDoc->m_pSelShape->GetRegion(Rgn);
	// get the bounds of the selected shape
	CRect Rect;
	int res=Rgn.GetRgnBox(&Rect);
	if(res!= ERROR && res!=NULLREGION)
		pDC-> InvertRect(&Rect);
}

void CPainterView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	CPainterDoc *pDoc=GetDocument();
	BOOL modified=FALSE;

	if(pDoc->m_pSelShape!=NULL)
		modified=pDoc->m_pSelShape->OnKeyDown(nChar, nRepCnt, nFlags, m_nMyFlags);
		
	switch(nChar)
	{
		case 16: m_nMyFlags=m_nMyFlags|SHIFT_HOLD; break; // shift
		case 17: m_nMyFlags=m_nMyFlags|CTRL_HOLD; break; // ctrl
	}	
		
	if(modified)
	{
		// mark the document as modified
		pDoc->SetModifiedFlag();
		// redraw the view
		Invalidate();
	}
	CScrollView::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CPainterView::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// todo: add a key handler or call the base class
	switch(nChar)
	{
		case 16: m_nMyFlags=m_nMyFlags^SHIFT_HOLD;	break; // shift
		case 17: m_nMyFlags=m_nMyFlags^CTRL_HOLD;	break; // ctrl
	}	
	CScrollView::OnKeyUp(nChar, nRepCnt, nFlags);
}


void CPainterView::OnEditChangeorderTop() 
{
	CPainterDoc *pDoc=GetDocument();
	if(pDoc->ChangeOrder(TOP))
	{
		// mark the document as modified
		pDoc->SetModifiedFlag();
		// redraw the view
		Invalidate();
	}
}

void CPainterView::OnEditChangeorderStepup() 
{
	CPainterDoc *pDoc=GetDocument();
	if(pDoc->ChangeOrder(STEPUP))
	{
		// mark the document as modified
		pDoc->SetModifiedFlag();
		// redraw the view
		Invalidate();
	}
}

void CPainterView::OnEditChangeorderStepdown() 
{
	CPainterDoc *pDoc=GetDocument();
	if(pDoc->ChangeOrder(STEPDOWN))
	{
		// mark the document as modified
		pDoc->SetModifiedFlag();
		// redraw the view
		Invalidate();
	}
}

void CPainterView::OnEditChangeorderBottom() 
{
	CPainterDoc *pDoc=GetDocument();
	if(pDoc->ChangeOrder(BOTTOM))
	{
		// mark the document as modified
		pDoc->SetModifiedFlag();
		// redraw the view
		Invalidate();
	}
}

void CPainterView::OnEditDelete() 
{
	// todo: add command handling here
	CPainterDoc *pDoc=GetDocument();
	if(pDoc->DeleteSelected())
	{
		// mark the document as modified
		pDoc->SetModifiedFlag();
		// redraw the view
		Invalidate();
	}
}
void CPainterView::SaveBMP(CString &FileName)
{
	// get the device context
	CDC *pwDC=GetDC();
	// prepare the device context
	OnPrepareDC(pwDC); 

	// store the current scroll position
	CPoint ScrollPos=GetScrollPosition();
	// scroll to the top-left corner before drawing
	ScrollToPosition(CPoint(0,0));

	
	// create a memory device context for the bitmap
	CDC MemDC; 
	// create a device context compatible with the window
	MemDC.CreateCompatibleDC(pwDC);
	// prepare the memory device context
	OnPrepareDC(&MemDC); 
	
	// get the document and sheet size
	CPainterDoc *pDoc=GetDocument();
	CSize	SizeTotal,
			SizeBMP;
	SizeTotal.cx = pDoc->m_wSheet_Width;
	SizeTotal.cy = pDoc->m_wSheet_Height;
	SizeBMP=SizeTotal;
	MemDC.LPtoDP(&SizeBMP);

	// create a bitmap for the sheet
	CBitmap BMP;
	BMP.CreateCompatibleBitmap(pwDC, SizeBMP.cx, SizeBMP.cy);
	// select the bitmap into the memory device context
	MemDC.SelectObject(&BMP);
 
	// fill the bitmap with white
	CBrush brush;
	CBrush *pBrushOld;
	if(brush.CreateSolidBrush(RGB(255,255,255)))
	{
 		pBrushOld=MemDC.SelectObject(&brush);
 		MemDC.PatBlt(0, 0, SizeTotal.cx, SizeTotal.cy, PATCOPY);
		MemDC.SelectObject(pBrushOld);
	}

	// draw all shapes into the bitmap
	OnDraw(&MemDC);
 
	// save the bitmap to a file
	SaveBitmapToBMPFile(FileName, BMP, MemDC);
	
	// release the window device context
	ReleaseDC(pwDC);
	// restore the scroll position
	ScrollToPosition(ScrollPos);
}

void CPainterView::OnSaveBmp() 
{
	CPainterDoc *pDoc=GetDocument();
	// use the document title as the file name
	CString FileName=pDoc->GetTitle();
	if(FileName.ReverseFind('.')>-1)
		FileName=FileName.Left(FileName.ReverseFind('.'));
	// set the file type filter
	CString Filter=_T("BMP File (*.bmp)|*.bmp|All Files (*.*)|*.*||");
	CString DefExt=_T("BMP");
	CFileDialog SaveDlg(FALSE, (LPCTSTR)DefExt, (LPCTSTR)FileName,
						OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
						(LPCTSTR)Filter, this);
	if(SaveDlg.DoModal()==IDCANCEL) return;
	SaveBMP(SaveDlg.GetPathName());
}