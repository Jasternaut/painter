#if !defined(AFX_HISTVIEW_H__5A2898D2_60B8_477C_A40B_FB7B0B4A7C6C__INCLUDED_)
#define AFX_HISTVIEW_H__5A2898D2_60B8_477C_A40B_FB7B0B4A7C6C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // end compiler version check
// histview.h: header file
//

/////////////////////////////////////////////////////////////////////////////
// chistview window

class CHistView : public CStatic
{
// construction
public:
	CHistView();

// attributes
public:
	int			m_iRange;		// number of histogram bins
	const DWORD	*m_pHist;		// pointer to histogram data
	COLORREF m_Color;		// histogram color

// operations
public:
	// set the histogram data
	void SetData(const DWORD *pHist,  int Range) {m_pHist=pHist; m_iRange=Range;};
	// set the histogram color
	void SetColor(const COLORREF &c) {m_Color=c;};
	

// overrides
	// classwizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHistView)
	//}}AFX_VIRTUAL

// implementation
public:
	virtual ~CHistView();

	// generated message map functions
protected:
	//{{AFX_MSG(CHistView)
	afx_msg void OnPaint();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// microsoft visual c++ inserts declarations before this line

#endif // end include guard
