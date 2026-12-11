#if !defined(AFX_DENOISEDLG_H__58BC603D_E427_4FF4_BD2C_5FBEDCD9A847__INCLUDED_)
#define AFX_DENOISEDLG_H__58BC603D_E427_4FF4_BD2C_5FBEDCD9A847__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // end compiler version check
// denoisedlg.h: header file
//

/////////////////////////////////////////////////////////////////////////////
// cdenoisedlg dialog

class CDeNoiseDlg : public CDialog
{
// construction
public:
	CDeNoiseDlg(CWnd* pParent = NULL);   // standard constructor

// dialog data
	//{{AFX_DATA(CDeNoiseDlg)
	enum { IDD = IDD_DENOISE };
	CSpinButtonCtrl	m_ctrlSpinK;
	double	m_dK;
	int		m_nWhatToDo;
	//}}AFX_DATA


// overrides
	// classwizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDeNoiseDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // dialog data exchange
	//}}AFX_VIRTUAL

// implementation
protected:

	// generated message map functions
	//{{AFX_MSG(CDeNoiseDlg)
	afx_msg void OnChangePosSpinK(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// microsoft visual c++ inserts declarations before this line

#endif // end include guard
