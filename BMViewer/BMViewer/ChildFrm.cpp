// childfrm.cpp: implementation of the cchildframe class
//

#include "stdafx.h"
#include "BMViewer.h"

#include "ChildFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// cchildframe

IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWnd)

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWnd)
	//{{AFX_MSG_MAP(CChildFrame)
		// classwizard adds and removes mapping macros here
		// do not edit these generated code blocks
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// cchildframe construction and destruction

CChildFrame::CChildFrame()
{
	// todo: add member initialization here
	
}

CChildFrame::~CChildFrame()
{
}

BOOL CChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// todo: change the window class or styles in the createstruct

	if( !CMDIChildWnd::PreCreateWindow(cs) )
		return FALSE;

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// cchildframe diagnostics

#ifdef _DEBUG
void CChildFrame::AssertValid() const
{
	CMDIChildWnd::AssertValid();
}

void CChildFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWnd::Dump(dc);
}

#endif // end debug check

/////////////////////////////////////////////////////////////////////////////
// cchildframe message handlers

BOOL CChildFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
	// todo: add child window setup or call the base class
	
//	return CMDIChildWnd::OnCreateClient(lpcs, pContext);
	return m_wndSplitter.Create( this,
		2, 2,                 // number of rows and columns
		CSize( 10, 10 ),      // minimum pane size
		pContext );
	
}
