// painterdoc.cpp: implementation of the cpainterdoc class
//

#include "stdafx.h"
#include "Painter.h"

#include "PainterDoc.h"
#include "PainterView.h"
#include "PagePropertyDlg.h"
#include "Shapes.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// cpainterdoc

IMPLEMENT_DYNCREATE(CPainterDoc, CDocument)

BEGIN_MESSAGE_MAP(CPainterDoc, CDocument)
	//{{AFX_MSG_MAP(CPainterDoc)
	ON_COMMAND(ID_FILE_PAGEPROPERTY, OnFilePageproperty)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// cpainterdoc construction and destruction

CPainterDoc::CPainterDoc()
{
	// use hundredths of a millimeter as the map unit
	m_wMap_Mode = MM_HIMETRIC;
	// set the default sheet size to a4
	m_wSheet_Width = 21000;
	m_wSheet_Height = 29700;
	// clear the selected shape
	m_pSelShape=NULL;
}

CPainterDoc::~CPainterDoc()
{
	// delete all shapes
	ClearShapesList();
}

BOOL CPainterDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// todo: add document reinitialization here
	// sdi documents reuse this document
	
	// clear the selected shape
	m_pSelShape=NULL;

	// delete all shapes
	ClearShapesList();
	// update all views
	UpdateAllViews(NULL);

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// cpainterdoc serialization

void CPainterDoc::Serialize(CArchive& ar)
{
	CString version;
	// store the document version
	WORD Index=0, i=0, version_n=0; 
	CPoint point;

	CBasePoint *pPolygon=NULL; 
	if (ar.IsStoring()) // saving
	{
		// write the current version
		version_n=3;
		version.Format(_T("pr%d"), version_n);
		ar << version;
		// write the map mode
		ar << m_wMap_Mode;
		// write the sheet size
		ar << m_wSheet_Width;
		ar << m_wSheet_Height;
	}
	else // loading
	{
		// read the document version
		ar >> version;
		//
		version_n=atoi((LPCSTR)(LPCTSTR)version.Right(1));
		switch(version_n) // load data for the detected version
		{
			case 2:
				pPolygon=new CPolygon;
				pPolygon->SetPen(RGB(0,0,0), 50, PS_GEOMETRIC);
				ar >> Index;
				// load the polygon points
				for(i=0; i<Index; i++)
				{
					ar >> point;
					((CPolygon*)pPolygon)->m_PointsArray.Add(point);
				}
			case 3:
				// read the map mode
				ar >> m_wMap_Mode;
				// read the sheet size
				ar >> m_wSheet_Width;
				ar >> m_wSheet_Height;
				break;
			default: 
				AfxMessageBox(_T("����������� ������"), MB_OK);
				return;
		}//switch(version)
	}
	
	// serialize the shape list
	m_ShapesList.Serialize(ar); 
	// add the converted legacy shape to the list
	if(pPolygon!=NULL)
		m_ShapesList.AddHead(pPolygon);
}



/////////////////////////////////////////////////////////////////////////////
// cpainterdoc diagnostics

#ifdef _DEBUG
void CPainterDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CPainterDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif // end debug check

/////////////////////////////////////////////////////////////////////////////
// cpainterdoc commands


void CPainterDoc::OnFilePageproperty() 
{
	// todo: handle page property changes
	CPagePropertyDlg PPDlg;
	// convert the sheet size from hundredths of a millimeter
	PPDlg.m_uWidth=m_wSheet_Width/100;
	PPDlg.m_uHeight=m_wSheet_Height/100;
	// show the dialog
	if(PPDlg.DoModal()==IDOK)
	{	// apply the new sheet size
		// convert back to hundredths of a millimeter
		m_wSheet_Width=PPDlg.m_uWidth*100;
		m_wSheet_Height=PPDlg.m_uHeight*100;
		// update all views
		UpdateAllViews(NULL);
	}
	
}

void CPainterDoc::ClearShapesList()
{
	// delete every shape
	POSITION pos=NULL;
	while(m_ShapesList.GetCount()>0) // while shapes remain
		delete m_ShapesList.RemoveHead(); // delete the first shape
}

CBasePoint* CPainterDoc::SelectShape(CPoint point)
{
	// prepare a region for hit testing
	CRgn Rgn;
	// get the list position
	POSITION pos=NULL;
	// start with the last shape
	if(m_ShapesList.GetCount()>0) pos=m_ShapesList.GetTailPosition();
	// search from the top of the drawing order
	while(pos!=NULL) 
	{
		m_pSelShape=m_ShapesList.GetPrev(pos);
		// clear the previous region
		Rgn.DeleteObject();
		m_pSelShape->GetRegion(Rgn);
		// return the first shape that contains the point
		if(Rgn.PtInRegion(point) ) return m_pSelShape;
	}
	// clear the selection when no shape contains the point
	return (m_pSelShape=NULL);
};

BOOL CPainterDoc::ChangeOrder(int code)
{
	if(m_pSelShape==NULL) return FALSE;
	CBasePoint *pShape=NULL;
	// locate the selected shape in the list
	POSITION pos=NULL, pastpos=NULL;
	// start with the last shape
	if(m_ShapesList.GetCount()>0) pos=m_ShapesList.GetTailPosition();
	// find the selected shape
	while(pos!=NULL) 
	{
		if(m_pSelShape==m_ShapesList.GetAt(pos)) break;
		m_ShapesList.GetPrev(pos);
	}
	if(pos==NULL) return FALSE;
	// move the selected shape to the requested position
	switch(code)
	{
		case TOP:
			m_ShapesList.RemoveAt(pos);
			m_ShapesList.AddTail(m_pSelShape);
			break;
		case BOTTOM:
			m_ShapesList.RemoveAt(pos);
			m_ShapesList.AddHead(m_pSelShape);
			break;
		case STEPUP:
			pastpos=pos;
			m_ShapesList.GetNext(pos);
			if(pos!=NULL)
			{
				m_ShapesList.RemoveAt(pastpos);
				m_ShapesList.InsertAfter(pos, m_pSelShape);
			}
			break;
		case STEPDOWN:
			pastpos=pos;
			m_ShapesList.GetPrev(pos);
			if(pos!=NULL)
			{
				m_ShapesList.RemoveAt(pastpos);
				m_ShapesList.InsertBefore(pos, m_pSelShape);
			}
			break;
	}

	return TRUE;				
};

BOOL CPainterDoc::DeleteSelected()
{
	if(m_pSelShape==NULL) return FALSE;
	CBasePoint *pShape=NULL;
	// locate the selected shape in the list
	POSITION pos=NULL, pastpos=NULL;
	// start with the last shape
	if(m_ShapesList.GetCount()>0) pos=m_ShapesList.GetTailPosition();
	// find the selected shape
	while(pos!=NULL) 
	{
		if(m_pSelShape==m_ShapesList.GetAt(pos)) break;
		m_ShapesList.GetPrev(pos);
	}
	if(pos!=NULL) // delete the selected shape
	{
		m_ShapesList.RemoveAt(pos);
		delete m_pSelShape;
		m_pSelShape=NULL;
		return TRUE;
	}
	return FALSE;
};

BOOL CPainterDoc::OnOpenDocument(LPCTSTR lpszPathName) 
{
	// clear the selected shape
	m_pSelShape=NULL;
	// delete all shapes
	ClearShapesList();

	if (!CDocument::OnOpenDocument(lpszPathName))
		return FALSE;
	
	// todo: add document setup here
	
	return TRUE;
}

void CPainterDoc::SetPatternForSelected(UINT Pattern_ID)
{
	if(m_pSelShape==NULL) return;
	m_pSelShape->SetBrush(RGB(0,0,0), Pattern_ID);
};