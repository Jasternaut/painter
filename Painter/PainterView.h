// painterview.h: interface of the cpainterview class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_PAINTERVIEW_H__F8B9924D_79CF_11D5_BB4A_20804AC10000__INCLUDED_)
#define AFX_PAINTERVIEW_H__F8B9924D_79CF_11D5_BB4A_20804AC10000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // end compiler version check

// drawing operations
#define OP_NOOPER	0
#define OP_LINE		1
#define OP_POINT	2
#define OP_CIRCLE	3
#define OP_SQUARE	4
#define OP_SURFACE	5
#define OP_ROUNDRECT	6
#define OP_ELLIPSE	7
#define OP_STAR		8
#define OP_SPLINE	9

#define OP_SELECT	10
#define OP_BITMAP	11

class CBasePoint;
class CPainterView : public CScrollView
{
protected: // create from serialization only
	CPainterView();
	DECLARE_DYNCREATE(CPainterView)

// attributes
public:
	// current drawing operation
	int m_CurOper;
	// cursor resources for drawing operations
	HCURSOR m_hcurCircle;	// circle cursor
	HCURSOR m_hcurSquare;	// square cursor
	HCURSOR m_hcurPolygon;	// polygon cursor
	HCURSOR m_hcurSurface;	// surface cursor
	// default cursor
	HCURSOR m_hcurDefault;	// default cursor handle

	// first and current pointer positions
	CPoint	m_FirstPoint, m_CurMovePoint;
	// held modifier keys
	UINT m_nMyFlags;
// operations
	CPainterDoc* GetDocument();
	void AddShape(int shape, CPoint first_point, CPoint second_point);
	CBasePoint* AddSurface(CPoint first_point, int size);
	void MarkSelectedShape(CDC *pDC);
	void DrawMoveLine(CPoint first_point, CPoint second_point);
	void SaveBMP(CString &fname);
	
// overrides
	// classwizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPainterView)
	public:
	virtual void OnDraw(CDC* pDC);  // draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
	protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	//}}AFX_VIRTUAL

// implementation
public:
	virtual ~CPainterView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// generated message map functions
protected:
	//{{AFX_MSG(CPainterView)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnEditAddshapePoint();
	afx_msg void OnEditAddshapeCircle();
	afx_msg void OnEditAddshapeSquare();
	afx_msg void OnEditAddshapeRoundrect();
	afx_msg void OnEditAddshapeEllipse();
	afx_msg void OnEditAddshapeStar();
	afx_msg void OnEditAddshapeSpline();
	afx_msg void OnEditAddshapeBitmap();
	afx_msg void OnEditApplyLabPattern();
	afx_msg void OnEditTransformRotCw();
	afx_msg void OnEditTransformRotCcw();
	afx_msg void OnEditTransformMovUp();
	afx_msg void OnEditTransformMovDown();
	afx_msg void OnEditTransformMovLeft();
	afx_msg void OnEditTransformMovRight();
	afx_msg void OnEditSelect();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnEditAddshapePolyline();
	afx_msg void OnEditAddshapePolygon();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnEditChangeorderTop();
	afx_msg void OnEditChangeorderStepup();
	afx_msg void OnEditChangeorderStepdown();
	afx_msg void OnEditChangeorderBottom();
	afx_msg void OnEditDelete();
	afx_msg void OnEditAddshapeSurface();
	//afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSaveBmp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version is in painterview.cpp
inline CPainterDoc* CPainterView::GetDocument()
   { return (CPainterDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// microsoft visual c++ inserts declarations before this line

#endif // end include guard
