#if !defined(AFX_BRIGHTCONTDLG_H__310F8D78_02DE_4055_A8DD_609EFC475802__INCLUDED_)
#define AFX_BRIGHTCONTDLG_H__310F8D78_02DE_4055_A8DD_609EFC475802__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // end compiler version check
// brightcontdlg.h: header file
//

/////////////////////////////////////////////////////////////////////////////
// cbrightcontdlg dialog

class CBrightContDlg : public CDialog
{
// construction
public:
	CBrightContDlg(CWnd* pParent = NULL);   // standard constructor

	int m_iBrightnessOffset;
	int m_iContrastOffset;
// dialog data
	//{{AFX_DATA(CBrightContDlg)
	enum { IDD = IDD_BRIGHT_CONT };
	CSliderCtrl	m_ctrlContrast;
	CSliderCtrl	m_ctrlBrightness;
	CString	m_strBrightness;
	CString	m_strContrast;
	//}}AFX_DATA


// overrides
	// classwizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBrightContDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // dialog data exchange
	//}}AFX_VIRTUAL

// implementation
protected:

	// generated message map functions
	//{{AFX_MSG(CBrightContDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// microsoft visual c++ inserts declarations before this line

#endif // end include guard
