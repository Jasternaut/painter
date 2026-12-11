// bmview.h: interface of the cbmview class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_BMVIEW_H__A58B1237_DC72_4389_BA43_93CC54F0F5EA__INCLUDED_)
#define AFX_BMVIEW_H__A58B1237_DC72_4389_BA43_93CC54F0F5EA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // end compiler version check


class CBMView : public CScrollView
{
	// timer id
	UINT m_nTimer;
	// original window title
	CString m_strOrgTitle;

	// off-screen bitmap
	CBitmap m_VirtScreenBitmap;	// bitmap
	CDC		m_VirtScreenDC;		// device context
	
	// image display settings
	double	m_dScale;
	int		m_nInterpolationMode;
	
protected: // create from serialization only
	CBMView();
	DECLARE_DYNCREATE(CBMView)

// attributes
public:
	CBMDoc* GetDocument();

// operations
public:
	BOOL UpdateVirtualScreen();

	void OnStartTimer();
	void OnStopTimer();
		
	afx_msg LONG OnStartTransform(UINT wParam, LONG lParam); 
	afx_msg LONG OnEndTransform(UINT wParam, LONG lParam); 
// overrides
	// classwizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBMView)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void OnInitialUpdate();
	protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnDraw(CDC* pDC);
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// implementation
public:
	virtual ~CBMView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// generated message map functions
protected:
	//{{AFX_MSG(CBMView)
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnViewZoomin();
	afx_msg void OnViewZoomout();
	afx_msg void OnViewInterpolationNearest();
	afx_msg void OnUpdateViewInterpolationNearest(CCmdUI* pCmdUI);
	afx_msg void OnViewInterpolationLinear();
	afx_msg void OnUpdateViewInterpolationLinear(CCmdUI* pCmdUI);
	afx_msg void OnViewInterpolationSpline();
	afx_msg void OnUpdateViewInterpolationSpline(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in bmview.cpp
inline CBMDoc* CBMView::GetDocument()
   { return (CBMDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// microsoft visual c++ inserts declarations before this line

#endif // end include guard
