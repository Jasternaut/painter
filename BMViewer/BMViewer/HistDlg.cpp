// histdlg.cpp: implementation file
//

#include "stdafx.h"
#include "BMViewer.h"
#include "HistDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// chistdlg dialog


CHistDlg::CHistDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CHistDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CHistDlg)
	m_strOffset_b = _T("");
	m_strOffset_t = _T("");
	//}}AFX_DATA_INIT

	m_iOffset_b=0;	
	m_iOffset_t=0;	
}


void CHistDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHistDlg)
	DDX_Control(pDX, IDC_HIST_VIEW, m_ctrlHist);
	DDX_Control(pDX, IDC_SLIDER_HIST_B, m_ctrlOffset_b);
	DDX_Control(pDX, IDC_SLIDER_HIST_T, m_ctrlOffset_t);
	DDX_Text(pDX, IDC_OFFSET_B_TXT, m_strOffset_b);
	DDX_Text(pDX, IDC_OFFSET_T_TXT, m_strOffset_t);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CHistDlg, CDialog)
	//{{AFX_MSG_MAP(CHistDlg)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// operations
/////////////////////////////////////////////////////////////////////////////
// chistdlg message handlers


BOOL CHistDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	// set the lower threshold range
	m_ctrlOffset_b.SetRange(0, 127);
	// start the lower threshold at zero
	m_ctrlOffset_b.SetPos(0);
	// set the upper threshold range
	m_ctrlOffset_t.SetRange(128, 255);
	// start the upper threshold at the maximum
	m_ctrlOffset_t.SetPos(255);
	// initialize the displayed offsets
	m_strOffset_b="0";
	m_strOffset_t="0";
	// set the histogram color
	m_ctrlHist.SetColor(RGB(0, 50, 50));

	UpdateData(FALSE);
	
	return TRUE;  // return true unless the dialog sets the focus
	              // return false only for ocx property pages
}

void CHistDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	m_strOffset_b.Format(_T("%d"), m_ctrlOffset_b.GetPos());
	m_strOffset_t.Format(_T("%d"), 255-m_ctrlOffset_t.GetPos());	
	UpdateData(FALSE);	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CHistDlg::OnOK() 
{
	m_iOffset_b=m_ctrlOffset_b.GetPos();	
	m_iOffset_t=255-m_ctrlOffset_t.GetPos();		
	CDialog::OnOK();
}
