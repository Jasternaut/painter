// bmviewer.h: main header for the bmviewer application
//

#if !defined(AFX_BMVIEWER_H__854A9B8C_6BD4_44CA_B4E4_F00CEF40C1E7__INCLUDED_)
#define AFX_BMVIEWER_H__854A9B8C_6BD4_44CA_B4E4_F00CEF40C1E7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // end compiler version check

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // resource identifiers


/////////////////////////////////////////////////////////////////////////////
// cbmapp implementation is in bmviewer.cpp
//

class CBMApp : public CWinApp
{
public:
	CBMApp();

// overrides
	// classwizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBMApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// implementation
	//{{AFX_MSG(CBMApp)
	afx_msg void OnAppAbout();
	afx_msg void OnFileNew();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// microsoft visual c++ inserts declarations before this line

#endif // end include guard
