#if !defined(AFX_HISTDLG_H__9AE8FB45_7BD7_48B0_B0F4_EFBDDB34E740__INCLUDED_)
#define AFX_HISTDLG_H__9AE8FB45_7BD7_48B0_B0F4_EFBDDB34E740__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // end compiler version check
// histdlg.h: header file
//

#include "HistView.h"
/////////////////////////////////////////////////////////////////////////////
// chistdlg dialog

class CHistDlg : public CDialog
{
// construction
public:
	CHistDlg(CWnd* pParent = NULL);   // standard constructor
// thresholds
	int		m_iOffset_b;	// lower threshold
	int		m_iOffset_t;	// upper threshold
// operations
	void SetData(const DWORD *pHist, int Range) {m_ctrlHist.SetData(pHist, Range);};
// dialog data
	//{{AFX_DATA(CHistDlg)
	enum { IDD = IDD_HIST };
	CHistView	m_ctrlHist;
	CSliderCtrl	m_ctrlOffset_b;
	CSliderCtrl	m_ctrlOffset_t;
	CString	m_strOffset_b;
	CString	m_strOffset_t;
	//}}AFX_DATA


// overrides
	// classwizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHistDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // dialog data exchange
	//}}AFX_VIRTUAL

// implementation
protected:

	// generated message map functions
	//{{AFX_MSG(CHistDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// microsoft visual c++ inserts declarations before this line

#endif // end include guard
