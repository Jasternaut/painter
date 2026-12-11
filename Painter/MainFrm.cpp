// mainfrm.cpp: implementation of the cmainframe class
//

#include "stdafx.h"
#include "Painter.h"
#include "PainterDoc.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// cmainframe

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	//{{AFX_MSG_MAP(CMainFrame)
		// classwizard adds and removes mapping macros here
		// do not edit these generated code blocks
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
	ON_WM_NOTIFYFORMAT()
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};

/////////////////////////////////////////////////////////////////////////////
// cmainframe construction and destruction

CMainFrame::CMainFrame()
{
	// todo: add member initialization here
	
}

CMainFrame::~CMainFrame()
{
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // failed to create the toolbar
	}

	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // failed to create the status bar
	}

	// enable toolbar docking
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndToolBar);

	// create the image pattern bar
	if (!m_dlgBarImages.Create(this, IDD_IMAGES, WS_CHILD | CBRS_BOTTOM, 
      IDD_IMAGES))
	{
		TRACE0("Failed to create dialog bar\n");
		return -1;    
	}
	m_dlgBarImages.ShowWindow(SW_SHOW);
	FillPatternsList();

	return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CFrameWnd::PreCreateWindow(cs) )
		return FALSE;
	// todo: change the window class or styles in the createstruct

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// cmainframe diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}

#endif // end debug check


#define N_PATTERNS 8
void CMainFrame::FillPatternsList() 
{
	m_PatternsList.DeleteImageList();
	// create the pattern image list
	m_PatternsList.Create( 32, 32, ILC_COLOR24, 0, 1 );

	// load each pattern image into the list
	CBitmap bm;
	int index=0; // last pattern index

	bm.LoadBitmap(IDB_PATTERN0);
	index=m_PatternsList.Add(&bm, RGB(0, 0, 0)); 	bm.DeleteObject( );

	bm.LoadBitmap(IDB_PATTERN1);
	index=m_PatternsList.Add(&bm, RGB(0, 0, 0)); 	bm.DeleteObject( );

	bm.LoadBitmap(IDB_PATTERN2);
	index=m_PatternsList.Add(&bm, RGB(0, 0, 0)); 	bm.DeleteObject( );
	
	bm.LoadBitmap(IDB_PATTERN3);
	index=m_PatternsList.Add(&bm, RGB(0, 0, 0)); 	bm.DeleteObject( );
	
	bm.LoadBitmap(IDB_PATTERN4);
	index=m_PatternsList.Add(&bm, RGB(0, 0, 0)); 	bm.DeleteObject( );
	
	bm.LoadBitmap(IDB_PATTERN5);   
	index=m_PatternsList.Add(&bm, RGB(0, 0, 0)); 	bm.DeleteObject( );
	
	bm.LoadBitmap(IDB_PATTERN6);
	index=m_PatternsList.Add(&bm, RGB(0, 0, 0)); 	bm.DeleteObject( );
	
	bm.LoadBitmap(IDB_PATTERN7);
	index=m_PatternsList.Add(&bm, RGB(0, 0, 0)); 	bm.DeleteObject( );

	// get the pattern list control
	CListCtrl* pImageListCtrl = (CListCtrl*) m_dlgBarImages.GetDlgItem(IDC_IMAGE_LIST);
	ASSERT(pImageListCtrl!=NULL);
	pImageListCtrl->DeleteAllItems( );
	// add an item for each pattern
	CString Caption;
	for(int i=0; i<=index; i++)
	{	Caption.Format(_T("Pat %d"),i+1);
		pImageListCtrl->InsertItem( i, Caption, i );
	}
	// assign the image list to the control
	pImageListCtrl->SetImageList(&m_PatternsList, LVSIL_NORMAL);
}

void CMainFrame::SetSelectedPattern()
{
	CListCtrl* pImageListCtrl = (CListCtrl*) m_dlgBarImages.GetDlgItem(IDC_IMAGE_LIST);
	ASSERT(pImageListCtrl!=NULL);
	POSITION pos = pImageListCtrl->GetFirstSelectedItemPosition();
	int nItem=-1;
	if (pos != NULL)
		nItem = pImageListCtrl->GetNextSelectedItem(pos);
	if (nItem<0) return; // no pattern is selected
	UINT Pattern_ID=0;
	switch(nItem)
	{
		case 0: Pattern_ID=IDB_PATTERN0; break;
		case 1: Pattern_ID=IDB_PATTERN1; break;
		case 2: Pattern_ID=IDB_PATTERN2; break;
		case 3: Pattern_ID=IDB_PATTERN3; break;
		case 4: Pattern_ID=IDB_PATTERN4; break;
		case 5: Pattern_ID=IDB_PATTERN5; break;
		case 6: Pattern_ID=IDB_PATTERN6; break;
		case 7: Pattern_ID=IDB_PATTERN7; break;
	}
	
	// get the document
	CPainterDoc *pDoc=(CPainterDoc*)GetActiveDocument();
	pDoc->SetPatternForSelected(Pattern_ID);
	pDoc->UpdateAllViews(NULL);   
}

/////////////////////////////////////////////////////////////////////////////
// cmainframe message handlers


BOOL CMainFrame::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult) 
{
	if(wParam==IDC_IMAGE_LIST && ((NMHDR*)lParam)->code == NM_CLICK)
		SetSelectedPattern(); // update the selected pattern
	return CFrameWnd::OnNotify(wParam, lParam, pResult);
}
