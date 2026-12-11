// bmdoc.cpp: implementation of the cbmdoc class
//

#include "stdafx.h"
#include "BMViewer.h"

#include "BMViewerDoc.h"
#include "HistDlg.h"
#include "BrightContDlg.h"
#include "DeNoiseDlg.h"
#include "BMViewerView.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// cbmdoc

IMPLEMENT_DYNCREATE(CBMDoc, CDocument)

BEGIN_MESSAGE_MAP(CBMDoc, CDocument)
	//{{AFX_MSG_MAP(CBMDoc)
	ON_COMMAND(ID_EDIT_HISTOGRAM, OnEditHistogram)
	ON_COMMAND(ID_EDIT_UNDO, OnEditUndo)
	ON_COMMAND(ID_EDIT_BRIGHTNESSANDCONTRAST, OnEditBrightnessandcontrast)
	ON_COMMAND(ID_EDIT_INVERTCOLORS, OnEditInvertcolors)
	ON_COMMAND(ID_EDIT_BLUR, OnEditBlur)
	ON_COMMAND(ID_EDIT_SHARP, OnEditSharp)
	ON_COMMAND(ID_EDIT_CONTOUR, OnEditContour)
	ON_COMMAND(ID_EDIT_HALF, OnEditHalf)
	ON_UPDATE_COMMAND_UI(ID_EDIT_HALF, OnUpdateEditHalf)
	ON_COMMAND(ID_EDIT_EMBOSS, OnEditEmboss)
	ON_UPDATE_COMMAND_UI(ID_EDIT_BLUR, OnUpdateEditBlur)
	ON_UPDATE_COMMAND_UI(ID_EDIT_HISTOGRAM, OnUpdateEditHistogram)
	ON_UPDATE_COMMAND_UI(ID_EDIT_EMBOSS, OnUpdateEditEmboss)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SHARP, OnUpdateEditSharp)
	ON_UPDATE_COMMAND_UI(ID_EDIT_UNDO, OnUpdateEditUndo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CONTOUR, OnUpdateEditContour)
	ON_UPDATE_COMMAND_UI(ID_EDIT_BRIGHTNESSANDCONTRAST, OnUpdateEditBrightnessandcontrast)
	ON_UPDATE_COMMAND_UI(ID_EDIT_INVERTCOLORS, OnUpdateEditInvertcolors)
	ON_COMMAND(ID_EDIT_DENOISE, OnEditDenoise)
	ON_COMMAND(ID_EDIT_STOP, OnEditStop)
	ON_UPDATE_COMMAND_UI(ID_EDIT_STOP, OnUpdateEditStop)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DENOISE, OnUpdateEditDenoise)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// cbmdoc construction and destruction

CBMDoc::CBMDoc():m_EventDoTransform(FALSE, TRUE) 
{
	// todo: add one-time construction code here
	m_pCurBM=NULL;
	m_bEditable=FALSE;
	m_bEditHalf=FALSE;
	m_pCurFilter=NULL;

	//m_pEventDoTransform=new CEvent(FALSE, TRUE);
}

CBMDoc::~CBMDoc()
{
//	if(m_pEventDoTransform) delete m_pEventDoTransform;
}

BOOL CBMDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// todo: add document reinitialization here
	// sdi documents reuse this document
	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// cbmdoc serialization

void CBMDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// todo: add storing code here
	}
	else
	{
		// todo: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// cbmdoc diagnostics

#ifdef _DEBUG
void CBMDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CBMDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif // end debug check
/////////////////////////////////////////////////////////////////////////////
// cbmdoc operations

CSize CBMDoc::GetCurrentBMSize()
{
	CSize sz;
	if(m_pCurBM!=NULL)
	{
		sz.cx=m_pCurBM->GetBMWidth();
		sz.cy=m_pCurBM->GetBMHeight();
	}
	return sz;
};
int	CBMDoc::GetNCurrentBM()
{
	if(m_pCurBM==NULL || m_pCurBM==&m_BM[0]) return 0;
	else return 1;
};

CRaster* CBMDoc::GetCurrentBMPtr()
{
	return m_pCurBM;
}; 

CRaster* CBMDoc::GetBufferBMPtr()
{
	return &m_BM[1-GetNCurrentBM()];
};

void CBMDoc::SwapBM()
{
	m_pCurBM=GetBufferBMPtr();
};

BOOL CBMDoc::CreateCompatibleBuffer(LONG width/*=0*/, LONG height/*=0*/)
{
	if(!m_pCurBM) return FALSE;
	CRaster *pBuff=GetBufferBMPtr();
	if(!pBuff) return FALSE;
	return	pBuff->CreateCompatible(m_pCurBM->GetBMInfoPtr(), width, height);
};

void CBMDoc::Transform()
{
	AfxBeginThread(ThreadProc, this);
}

UINT CBMDoc::ThreadProc(LPVOID pv)
{
	CBMDoc* pDoc = (CBMDoc*)pv;

    if (pDoc == NULL ||
        !pDoc->IsKindOf(RUNTIME_CLASS(CBMDoc)))
    return 1;   // invalid document

	pDoc->TransformLoop();

	return 0;
};

void CBMDoc::TransformLoop()
{
	if(m_pCurFilter==NULL) return;
	if(!CreateCompatibleBuffer()) return;

	m_EventDoTransform.SetEvent();
	m_bEditable=FALSE;
	InformAllViews(UM_STARTTRANSFORM);
	
	CRaster	*pSBM=GetCurrentBMPtr(),	// source bitmap
			*pDBM=GetBufferBMPtr();		// destination bitmap
	// give the source and destination bitmaps to the filter
	m_pCurFilter->SetBuffers(pSBM, pDBM);

	for(LONG y=0; y<pSBM->GetBMHeight(); y++)
	{
		// update the progress percentage
		InterlockedExchange(&m_lExecutedPercent, 100*y/pSBM->GetBMHeight());
		// stop if a transform is no longer active
		if(!m_EventDoTransform.Lock(0))
		{
			InformAllViews(UM_ENDOFTRANSFORM, FALSE, 0);
			m_bEditable=TRUE;
			return;
		}
		LONG x=0;
		if( m_bEditHalf ) // process only the right half of the image
		{
			// copy the left half before processing the right half
			x=pSBM->GetBMWidth()/2;
			BYTE *pSPix=NULL,  *pDPix=NULL;
			// get the first pixel in each row
			if(	(pSPix=pSBM->GetPixPtr(0, y))!=NULL && 
				(pDPix=pDBM->GetPixPtr(0, y))!=NULL)
			// this copy assumes 24-bit pixels with three bytes per pixel
			memcpy(pDPix, pSPix, 3*x); 
		}
		// process the selected part of the image
		for(; x<pSBM->GetBMWidth(); x++)
			m_pCurFilter->TransformPix(x, y);
			
	}
	m_EventDoTransform.ResetEvent();
	m_bEditable=TRUE;
	
	SwapBM();	// make the output bitmap current
	SetModifiedFlag(); // mark the document as modified

	InformAllViews(UM_ENDOFTRANSFORM, TRUE, 0);
	return;
};

void CBMDoc::InformAllViews(UINT msg, WPARAM wPar/*=0*/, LPARAM lPar/*=0*/)
{
	POSITION pos = GetFirstViewPosition();
	while (pos != NULL)
	{
		CBMView* pView = (CBMView*)GetNextView(pos);
		PostMessage( pView->m_hWnd, msg, wPar, lPar);
	}   
}

void CBMDoc::DrawCurrent()
{
	// refresh the virtual screen in every view
	POSITION pos = GetFirstViewPosition();
	while (pos != NULL)
	{
		CBMView* pView = (CBMView*)GetNextView(pos);
		pView->UpdateVirtualScreen();
		
	}   
}


/////////////////////////////////////////////////////////////////////////////
// cbmdoc commands

BOOL CBMDoc::OnOpenDocument(LPCTSTR lpszPathName) 
{
	if (!CDocument::OnOpenDocument(lpszPathName))
		return FALSE;
	
	// load the image from the file
	if(m_BM[0].LoadBMP(lpszPathName))
	{
		m_pCurBM=&m_BM[0];
		// allow editing only for 24-bit rgb images
		if(m_pCurBM->GetBMInfoPtr()->bmiHeader.biBitCount!=24)
			m_bEditable=FALSE;
		else
			m_bEditable=TRUE;
			
		return TRUE;
	}

	return FALSE;
}


BOOL CBMDoc::OnSaveDocument(LPCTSTR lpszPathName) 
{
	if( m_pCurBM!=NULL && m_pCurBM->SaveBMP(lpszPathName))
	{
		SetModifiedFlag(FALSE);
		return TRUE;
	}
	else 
		return FALSE;
}

void CBMDoc::OnEditUndo() 
{
	SwapBM();			// make the output bitmap current
	DrawCurrent();		// refresh all views
	SetModifiedFlag();	// mark the document as modified
}

void CBMDoc::OnEditHistogram() 
{
	const int Range=256;
	DWORD Hist[Range]; // histogram bins

	// calculate the histogram
	if(m_pCurBM==NULL || !m_pCurBM->GetHistogham(Hist, Range))
		return;
	// open the histogram dialog
	CHistDlg HDlg; 
	// pass the histogram data to the dialog
	HDlg.SetData(Hist, Range);
	// show the dialog
	if(HDlg.DoModal()==IDCANCEL) return;
	// check whether the user selected an offset
	if(HDlg.m_iOffset_b !=0 || HDlg.m_iOffset_t!=NULL) 
	{
		// configure the histogram filter
		m_HistogramFilter.Init(HDlg.m_iOffset_b, HDlg.m_iOffset_t);
		// select the filter
		m_pCurFilter=&m_HistogramFilter;
		// start the transform
		Transform();
	}
}

void CBMDoc::OnEditBrightnessandcontrast() 
{

	CBrightContDlg BCDlg;
	if(BCDlg.DoModal()==IDCANCEL) return;

	if(BCDlg.m_iBrightnessOffset!=0 || BCDlg.m_iContrastOffset!=0) 
	{
		m_BrightContFilter.Init(BCDlg.m_iBrightnessOffset,
								BCDlg.m_iContrastOffset);
		m_pCurFilter=&m_BrightContFilter;
		Transform();
	}
}

void CBMDoc::OnEditInvertcolors() 
{
	m_pCurFilter=&m_InvertColorsFilter;
	Transform();
}

void CBMDoc::OnEditEmboss() 
{
	m_pCurFilter=&m_EmbossFilter;
	Transform();
}
void CBMDoc::OnEditBlur() 
{
	m_pCurFilter=&m_BlurFilter;
	Transform();
}

void CBMDoc::OnEditContour() 
{
	m_pCurFilter=&m_ContourFilter;
	Transform();
}

void CBMDoc::OnEditSharp() 
{
	m_pCurFilter=&m_SharpFilter;
	Transform();
}

void CBMDoc::OnEditDenoise() 
{
	static double k=m_DenoiseFilter.m_dK;
	static int what_to_do=0;
	CDeNoiseDlg DNDlg; 
	DNDlg.m_dK=k;
	DNDlg.m_nWhatToDo=what_to_do;
	
	if(DNDlg.DoModal()!=IDOK) return;
	k=m_DenoiseFilter.m_dK=DNDlg.m_dK;
	what_to_do=m_DenoiseFilter.m_nWhatToDo=DNDlg.m_nWhatToDo;

	m_pCurFilter=&m_DenoiseFilter;

	Transform();
}


void CBMDoc::OnEditHalf() 
{
	m_bEditHalf=!m_bEditHalf;
}

void CBMDoc::OnUpdateEditHalf(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bEditHalf);
	pCmdUI->Enable(m_bEditable);
}

void CBMDoc::OnUpdateEditUndo(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(IsModified());
}

void CBMDoc::OnUpdateEditBlur(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_bEditable);
}

void CBMDoc::OnUpdateEditHistogram(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_bEditable);
}

void CBMDoc::OnUpdateEditEmboss(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_bEditable);
}

void CBMDoc::OnUpdateEditSharp(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_bEditable);
}

void CBMDoc::OnUpdateEditContour(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_bEditable);
}

void CBMDoc::OnUpdateEditBrightnessandcontrast(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_bEditable);
}

void CBMDoc::OnUpdateEditInvertcolors(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_bEditable);
}

void CBMDoc::OnUpdateEditDenoise(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_bEditable);
}

void CBMDoc::OnEditStop() 
{
	m_EventDoTransform.ResetEvent();
}

void CBMDoc::OnUpdateEditStop(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_EventDoTransform.Lock(0));	
}

