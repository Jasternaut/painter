// bmviewer.cpp: application class behavior
//

#include "stdafx.h"
#include "BMViewer.h"

#include "MainFrm.h"
#include "ChildFrm.h"
#include "BMViewerDoc.h"
#include "BMViewerView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// cbmapp

BEGIN_MESSAGE_MAP(CBMApp, CWinApp)
	//{{AFX_MSG_MAP(CBMApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
	ON_COMMAND(ID_FILE_NEW, OnFileNew)
	//}}AFX_MSG_MAP
	// standard file commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
	// print setup command
	ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// cbmapp construction

CBMApp::CBMApp()
{
	// todo: add construction code here
	// place initialization in initinstance
}

/////////////////////////////////////////////////////////////////////////////
// the application object

CBMApp theApp;

/////////////////////////////////////////////////////////////////////////////
// cbmapp initialization

BOOL CBMApp::InitInstance()
{
	AfxEnableControlContainer();

	// standard initialization
	// remove unused routines to reduce the executable size

#ifdef _AFXDLL
	Enable3dControls();			// enable 3d controls for shared mfc
#else
	Enable3dControlsStatic();	// enable 3d controls for static mfc
#endif

	// set the registry key for application settings
	SetRegistryKey(_T("Local AppWizard-Generated Applications"));

	LoadStdProfileSettings();  // load standard ini settings, including recent files

	// register the document template that connects documents, frames, and views

	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(
		IDR_BMVIEWTYPE,
		RUNTIME_CLASS(CBMDoc),
		RUNTIME_CLASS(CChildFrame), // custom mdi child frame
		RUNTIME_CLASS(CBMView));
	AddDocTemplate(pDocTemplate);

	// create the main mdi frame window
	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame->LoadFrame(IDR_MAINFRAME))
		return FALSE;
	m_pMainWnd = pMainFrame;

	// parse the command line for shell commands and file paths
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);

	// run the requested command
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;

	// show and update the main window
	pMainFrame->ShowWindow(m_nCmdShow);
	pMainFrame->UpdateWindow();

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
END_MESSAGE_MAP()

// show the about dialog
void CBMApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// cbmapp message handlers



void CBMApp::OnFileNew() 
{
	// todo: add command handling here
	
}
