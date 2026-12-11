#if !defined(AFX_PAGEPROPERTYDLG_H__A81FE4D2_5222_4150_A8F9_A91020C55D95__INCLUDED_)
#define AFX_PAGEPROPERTYDLG_H__A81FE4D2_5222_4150_A8F9_A91020C55D95__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // end compiler version check
// pagepropertydlg.h: header file
//

/////////////////////////////////////////////////////////////////////////////
// cpagepropertydlg dialog

class CPagePropertyDlg : public CDialog
{
// construction
public:
	CPagePropertyDlg(CWnd* pParent = NULL);   // standard constructor

// dialog data
	//{{AFX_DATA(CPagePropertyDlg)
	enum { IDD = IDD_PAGE_PROPERTY };
	CSpinButtonCtrl	m_ctlSpinWidth;
	CSpinButtonCtrl	m_ctlSpinHeight;
	UINT	m_uHeight;
	UINT	m_uWidth;
	//}}AFX_DATA


// overrides
	// classwizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPagePropertyDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// implementation
protected:

 // generated message map functions
	//{{AFX_MSG(CPagePropertyDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// microsoft visual c++ inserts declarations before this line

#endif // end include guard
