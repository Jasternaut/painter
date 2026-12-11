// bmview.cpp: implementation of the cbmview class
//

#include "stdafx.h"
#include "BMViewer.h"

#include "BMViewerDoc.h"
#include "BMViewerView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// cbmview

IMPLEMENT_DYNCREATE(CBMView, CScrollView)

BEGIN_MESSAGE_MAP(CBMView, CScrollView)
	ON_MESSAGE(UM_STARTTRANSFORM, OnStartTransform)
	ON_MESSAGE(UM_ENDOFTRANSFORM, OnEndTransform)
	//{{AFX_MSG_MAP(CBMView)
	ON_WM_ERASEBKGND()
	ON_WM_TIMER()
	ON_WM_CREATE()
	ON_COMMAND(ID_VIEW_ZOOMIN, OnViewZoomin)
	ON_COMMAND(ID_VIEW_ZOOMOUT, OnViewZoomout)
	ON_COMMAND(ID_VIEW_INTERPOLATION_NEAREST, OnViewInterpolationNearest)
	ON_UPDATE_COMMAND_UI(ID_VIEW_INTERPOLATION_NEAREST, OnUpdateViewInterpolationNearest)
	ON_COMMAND(ID_VIEW_INTERPOLATION_LINEAR, OnViewInterpolationLinear)
	ON_UPDATE_COMMAND_UI(ID_VIEW_INTERPOLATION_LINEAR, OnUpdateViewInterpolationLinear)
	ON_COMMAND(ID_VIEW_INTERPOLATION_SPLINE, OnViewInterpolationSpline)
	ON_UPDATE_COMMAND_UI(ID_VIEW_INTERPOLATION_SPLINE, OnUpdateViewInterpolationSpline)
	//}}AFX_MSG_MAP
	// standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CScrollView::OnFilePrintPreview)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// cbmview construction and destruction

CBMView::CBMView()
{
	m_dScale=1.0;
	m_nInterpolationMode=RASTER_INTERPOLATION_NEAREST;
}

CBMView::~CBMView()
{
}

BOOL CBMView::PreCreateWindow(CREATESTRUCT& cs)
{
	// todo: change the window class or styles in the createstruct

	return CScrollView::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// cbmview drawing

#define GRAY RGB(127, 127, 127)
BOOL CBMView::UpdateVirtualScreen()
{
	CBMDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	CRaster* pCurBM=pDoc->GetCurrentBMPtr(); 
	if(pCurBM==NULL) return FALSE;
	
	LONG imgw=static_cast<LONG>(pCurBM->GetBMWidth()*m_dScale);
	LONG imgh=static_cast<LONG>(pCurBM->GetBMHeight()*m_dScale);
	
	BITMAP BMStruct; BMStruct.bmWidth=BMStruct.bmHeight=0;
	if(m_VirtScreenBitmap.GetSafeHandle( ))
		m_VirtScreenBitmap.GetBitmap(&BMStruct);

	if(	BMStruct.bmWidth<imgw || BMStruct.bmHeight<imgh)
	{
		CPaintDC dc(this); 
		int scrw=dc.GetDeviceCaps(HORZRES);
		int scrh=dc.GetDeviceCaps(VERTRES);
		
		CBitmap TempBM; TempBM.CreateCompatibleBitmap(&dc,1,1);
		m_VirtScreenDC.SelectObject(&TempBM);

		m_VirtScreenBitmap.DeleteObject();
				
		if(!m_VirtScreenBitmap.CreateCompatibleBitmap(&dc,	(imgw<scrw?scrw:imgw),
															(imgh<scrh?scrh:imgh)))
			return FALSE;
		m_VirtScreenDC.SelectObject(&m_VirtScreenBitmap);
	}
	
	CBrush FonBrush(GRAY);
	m_VirtScreenBitmap.GetBitmap(&BMStruct); // read the bitmap size
	m_VirtScreenDC.FillRect(&CRect(0,0, BMStruct.bmWidth, BMStruct.bmHeight), &FonBrush);

	pCurBM->DrawBitmap(&m_VirtScreenDC, 0, 0, m_dScale, m_nInterpolationMode);
		
	Invalidate();
	return TRUE;
};

void CBMView::OnDraw(CDC* pDC) 
{
	// todo: add view-specific drawing or call the base class
	CBMDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	
	CRect ClientRect;
	GetClientRect(&ClientRect);

	CPoint ScrollPos=GetScrollPosition();

	pDC->BitBlt(ScrollPos.x, ScrollPos.y, ClientRect.Width(), ClientRect.Height(),
		&m_VirtScreenDC, ScrollPos.x, ScrollPos.y, SRCCOPY);
}

void CBMView::OnInitialUpdate()
{
	CScrollView::OnInitialUpdate();
	
}

/////////////////////////////////////////////////////////////////////////////
// cbmview printing

BOOL CBMView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// prepare the print job
	return DoPreparePrinting(pInfo);
}

void CBMView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// todo: add print setup here
}

void CBMView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// todo: add print cleanup here
}

/////////////////////////////////////////////////////////////////////////////
// cbmview diagnostics

#ifdef _DEBUG
void CBMView::AssertValid() const
{
	CScrollView::AssertValid();
}

void CBMView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}

CBMDoc* CBMView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CBMDoc)));
	return (CBMDoc*)m_pDocument;
}
#endif // end debug check

/////////////////////////////////////////////////////////////////////////////
// cbmview message handlers

int CBMView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CScrollView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// todo: add view-specific setup here
	
	CPaintDC dc(this); 
	m_VirtScreenDC.CreateCompatibleDC(&dc);

	return 0;
}

void CBMView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{
	CBMDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	
	if(UpdateVirtualScreen())
	{
		CSize ScrollSize;
		
		ScrollSize=pDoc->GetCurrentBMSize();
		ScrollSize.cx=static_cast<LONG>(ScrollSize.cx*m_dScale);
		ScrollSize.cy=static_cast<LONG>(ScrollSize.cy*m_dScale);
		SetScrollSizes(MM_TEXT, ScrollSize);
	}
	else 
		AfxMessageBox((LPCTSTR)"������ ��� ������ �� ����������� �����");

	CScrollView::OnUpdate(pSender, lHint, pHint); 
}

void CBMView::OnPrint(CDC* pDC, CPrintInfo* pInfo) 
{
	int DXRes=pDC->GetDeviceCaps(LOGPIXELSX);
	int DYRes=pDC->GetDeviceCaps(LOGPIXELSY);

   	CBMDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	CRaster* pCurPic=pDoc->GetCurrentBMPtr(); 
	if(pCurPic==NULL) return;
	
	LONG  height, width;
	double resx, resy; 
    	width=pCurPic->GetBMWidth();
	height=pCurPic->GetBMHeight();

	resx=((double)pCurPic->GetBMInfoPtr()->bmiHeader.biXPelsPerMeter); 
	resy=((double)pCurPic->GetBMInfoPtr()->bmiHeader.biYPelsPerMeter);
	resx*=(25.4/1000);
	resy*=(25.4/1000);
	if(resx<=0 || resx> 3000) resx=72;
	if(resy<=0 || resy> 3000) resy=72;

	width=(int)(((double)width)*DXRes/resx+0.5);
	height=(int)(((double)height)*DYRes/resy+0.5);

	pCurPic->DrawBitmap( pDC, 0, 0, width, height);
	
};


BOOL CBMView::OnEraseBkgnd(CDC* pDC) 
{
	// todo: add a message handler or call the base class
	
	return TRUE;
}

LONG CBMView::OnStartTransform(UINT wParam, LONG lParam)
{
	OnStartTimer();
	return 0;
}


LONG CBMView::OnEndTransform(UINT wParam, LONG lParam)
{
	OnStopTimer();
	if(wParam)
		UpdateVirtualScreen();
	
	return 0;
}

void CBMView::OnStartTimer() 
{
	CFrameWnd* pFrame=GetParentFrame();
	pFrame->GetWindowText(m_strOrgTitle);
	
	m_nTimer = SetTimer(1, 100, 0);
}

void CBMView::OnTimer(UINT nIDEvent) 
{
	// todo: add a message handler or call the base class
	CBMDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	
	CFrameWnd* pFrame=GetParentFrame();
	
	LONG exproc=0;
	InterlockedExchange(&exproc, pDoc->m_lExecutedPercent);
	
	CString title;
	title.Format(_T("%s : %d "), m_strOrgTitle, exproc);
	pFrame->SetWindowText(title);
	
	CScrollView::OnTimer(nIDEvent);
}

void CBMView::OnStopTimer() 
{
	CFrameWnd* pFrame=GetParentFrame();
	pFrame->SetWindowText(m_strOrgTitle);
	
	KillTimer(m_nTimer);   
}


void CBMView::OnViewZoomin() 
{
	// todo: add command handling here
	m_dScale*=2;
	OnUpdate(NULL, 0, NULL);  
	
}

void CBMView::OnViewZoomout() 
{
	// todo: add command handling here
	m_dScale/=2;
	OnUpdate(NULL, 0, NULL);        
	
}

void CBMView::OnViewInterpolationNearest()
{
	m_nInterpolationMode = RASTER_INTERPOLATION_NEAREST;
	OnUpdate(NULL, 0, NULL); 
}

void CBMView::OnUpdateViewInterpolationNearest(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_nInterpolationMode == RASTER_INTERPOLATION_NEAREST);
}

void CBMView::OnViewInterpolationLinear()
{
	m_nInterpolationMode = RASTER_INTERPOLATION_LINEAR;
	OnUpdate(NULL, 0, NULL); 
}

void CBMView::OnUpdateViewInterpolationLinear(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_nInterpolationMode == RASTER_INTERPOLATION_LINEAR);
}

void CBMView::OnViewInterpolationSpline()
{
	m_nInterpolationMode = RASTER_INTERPOLATION_SPLINE;
	OnUpdate(NULL, 0, NULL);
}

void CBMView::OnUpdateViewInterpolationSpline(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_nInterpolationMode == RASTER_INTERPOLATION_SPLINE);
}
