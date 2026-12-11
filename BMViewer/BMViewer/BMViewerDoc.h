// bmdoc.h: interface of the cbmdoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_BMDOC_H__0CC04D31_A879_4674_AAD5_292699AE7BA7__INCLUDED_)
#define AFX_BMDOC_H__0CC04D31_A879_4674_AAD5_292699AE7BA7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // end compiler version check

#include <afxmt.h>
#include "Raster.h"
#include "Filter.h"

#define UM_STARTTRANSFORM	WM_USER+0x8000
#define UM_ENDOFTRANSFORM	UM_STARTTRANSFORM+1

class CBMDoc : public CDocument
{
protected: // create from serialization only
	CBMDoc();
	DECLARE_DYNCREATE(CBMDoc)

// attributes
public:
	// edit state
	BOOL	m_bEditable;	// allow image editing
	BOOL	m_bEditHalf;	// edit only half of the image
	CEvent	m_EventDoTransform; // transform event
	// progress
	LONG	m_lExecutedPercent;

	// image buffers
	CRaster m_BM[2];	// source and destination bitmaps
	CRaster *m_pCurBM;	// current bitmap
	
	// filters
	CFilter	*m_pCurFilter;
	CBrightCont m_BrightContFilter;
	CHistogram	m_HistogramFilter;
	CInvertColors m_InvertColorsFilter;
	CEmboss m_EmbossFilter;

	CBlur	m_BlurFilter;
	CContour m_ContourFilter;
	CSharp	m_SharpFilter;
	CDeNoise	m_DenoiseFilter;

// operations
public:
	CSize GetCurrentBMSize();
	// get the current bitmap index
	int	GetNCurrentBM(); 
	// get the current bitmap
	CRaster* GetCurrentBMPtr(); 
	// get the output bitmap
	CRaster* GetBufferBMPtr();
	// swap the current and output bitmaps
	void SwapBM();
	// refresh all views
	void DrawCurrent();
	// create an output bitmap with the requested size
	BOOL CreateCompatibleBuffer(LONG width=0, LONG height=0);
	// start the transform
	void Transform();
	
protected:
	// transform thread entry point
	static UINT ThreadProc(LPVOID pv);
	// process the image until the transform completes or stops
	void TransformLoop();
	// send a message to every view
	void InformAllViews(UINT msg, WPARAM wPar=0, LPARAM lPar=0);
		
public:
// overrides
	// classwizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBMDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
	virtual BOOL OnSaveDocument(LPCTSTR lpszPathName);
	//}}AFX_VIRTUAL

// implementation
public:
	virtual ~CBMDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
// generated message map functions
protected:
	//{{AFX_MSG(CBMDoc)
	afx_msg void OnEditHistogram();
	afx_msg void OnEditUndo();
	afx_msg void OnEditBrightnessandcontrast();
	afx_msg void OnEditInvertcolors();
	afx_msg void OnEditBlur();
	afx_msg void OnEditSharp();
	afx_msg void OnEditContour();
	afx_msg void OnEditHalf();
	afx_msg void OnUpdateEditHalf(CCmdUI* pCmdUI);
	afx_msg void OnEditEmboss();
	afx_msg void OnUpdateEditBlur(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditHistogram(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditEmboss(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditSharp(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditUndo(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditContour(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditBrightnessandcontrast(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditInvertcolors(CCmdUI* pCmdUI);
	afx_msg void OnEditDenoise();
	afx_msg void OnEditStop();
	afx_msg void OnUpdateEditStop(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditDenoise(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// microsoft visual c++ inserts declarations before this line

#endif // end include guard
