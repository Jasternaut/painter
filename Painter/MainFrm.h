// mainfrm.h: interface of the cmainframe class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_MAINFRM_H__F8B99249_79CF_11D5_BB4A_20804AC10000__INCLUDED_)
#define AFX_MAINFRM_H__F8B99249_79CF_11D5_BB4A_20804AC10000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // end compiler version check

class CMainFrame : public CFrameWnd
{
	
protected: // create from serialization only
	CMainFrame();
	DECLARE_DYNCREATE(CMainFrame)

// attributes
public:
	CDialogBar  m_dlgBarImages; // pattern toolbar
	CImageList	m_PatternsList;	// pattern images
// operations
public:
	void FillPatternsList();	// load the pattern images
	void SetSelectedPattern();	// apply the selected pattern

// overrides
	// classwizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainFrame)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	//}}AFX_VIRTUAL

// implementation
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // embedded control bars
	CStatusBar  m_wndStatusBar;
	CToolBar    m_wndToolBar;

// generated message map functions
protected:
	//{{AFX_MSG(CMainFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
		// classwizard adds and removes member functions here
		// do not edit these generated code blocks
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// microsoft visual c++ inserts declarations before this line

#endif // end include guard
