// painter.h: main header for the painter application
//

#if !defined(AFX_PAINTER_H__F8B99245_79CF_11D5_BB4A_20804AC10000__INCLUDED_)
#define AFX_PAINTER_H__F8B99245_79CF_11D5_BB4A_20804AC10000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // end compiler version check

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// cpainterapp implementation is in painter.cpp
//

class CPainterApp : public CWinApp
{
public:
	CPainterApp();

// overrides
	// classwizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPainterApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// implementation
	//{{AFX_MSG(CPainterApp)
	afx_msg void OnAppAbout();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// microsoft visual c++ inserts declarations before this line

#endif // end include guard
