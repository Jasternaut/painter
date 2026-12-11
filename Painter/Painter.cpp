// painter.cpp: defines the application class behavior
//

#include "stdafx.h"
#include "Painter.h"

#include "MainFrm.h"
#include "PainterDoc.h"
#include "PainterView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// cpainterapp

BEGIN_MESSAGE_MAP(CPainterApp, CWinApp)
	//{{AFX_MSG_MAP(CPainterApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
	//}}AFX_MSG_MAP
	// standard file commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
	// print setup command
	ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// cpainterapp construction

CPainterApp::CPainterApp()
{
	// todo: add construction code here
	// place initialization in initinstance
}

/////////////////////////////////////////////////////////////////////////////
// the application object

CPainterApp theApp;

/////////////////////////////////////////////////////////////////////////////
// cpainterapp initialization

BOOL CPainterApp::InitInstance()
{
	AfxEnableControlContainer();

	// standard initialization
	// remove unused initialization routines to reduce the executable size

#ifdef _AFXDLL
	Enable3dControls();			// enable 3d controls for shared mfc
#else
	Enable3dControlsStatic();	// enable 3d controls for static mfc
#endif

	// set the registry key used to store application settings
	SetRegistryKey(_T("Local AppWizard-Generated Applications"));

	LoadStdProfileSettings();  // load standard ini settings, including recent files

	// register the document template that connects documents, frames, and views

	CSingleDocTemplate* pDocTemplate;
	pDocTemplate = new CSingleDocTemplate(
		IDR_MAINFRAME,
		RUNTIME_CLASS(CPainterDoc),
		RUNTIME_CLASS(CMainFrame),       // main sdi frame window
		RUNTIME_CLASS(CPainterView));
	AddDocTemplate(pDocTemplate);

	// parse the command line for shell commands and file paths
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);

	// run the requested command
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;

	// show and update the main window
	m_pMainWnd->ShowWindow(SW_SHOW);
	m_pMainWnd->UpdateWindow();

	return TRUE;
}


/////////////////////////////////////////////////////////////////////////////
// about dialog

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// dialog data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// classwizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // dialog data exchange
	//}}AFX_VIRTUAL

// implementation
protected:
	//{{AFX_MSG(CAboutDlg)
		// no message handlers
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// no message handlers
	//}}AFX_MSG_MAP
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

// show the about dialog
void CPainterApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// cpainterapp message handlers




void CAboutDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// todo: update the dialog icon when the pointer moves
	HICON hIcon;	
	CRect IconRect;
	// set the icon bounds
	IconRect.left=11; IconRect.top=17;
	IconRect.right=IconRect.left+20; IconRect.bottom=IconRect.top+20;
	// convert the bounds to dialog units
	MapDialogRect(&IconRect);
	// check whether the pointer is over the icon
	if(IconRect.PtInRect(point))
		hIcon=AfxGetApp()->LoadIcon(IDR_MAINFRAME1); // load the highlighted icon
	else hIcon=AfxGetApp()->LoadIcon(IDR_MAINFRAME); // load the default icon
	// get the icon control
	CWnd* pIcinWnd = GetDlgItem(IDC_STATIC_ICON);
	ASSERT(pIcinWnd!=NULL);
	// update the icon
	((CStatic*)pIcinWnd)->SetIcon(hIcon);

	CDialog::OnMouseMove(nFlags, point);
}
