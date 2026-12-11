// painterdoc.h: interface of the cpainterdoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_PAINTERDOC_H__F8B9924B_79CF_11D5_BB4A_20804AC10000__INCLUDED_)
#define AFX_PAINTERDOC_H__F8B9924B_79CF_11D5_BB4A_20804AC10000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // end compiler version check


#define TOP			0
#define BOTTOM		1
#define STEPUP		2
#define STEPDOWN	3

class CBasePoint;
class CPainterDoc : public CDocument
{
protected: 
	CPainterDoc();
	DECLARE_DYNCREATE(CPainterDoc)

// sheet settings
public:
	// sheet width
	WORD m_wSheet_Width;
	// sheet height
	WORD m_wSheet_Height;
	// map mode
	WORD m_wMap_Mode;

	// shapes in drawing order
	CTypedPtrList<CObList, CBasePoint*> m_ShapesList;
	// selected shape
	CBasePoint* m_pSelShape;  

	
// operations
public:
	// delete all shapes
	void ClearShapesList();
	// select a shape at the given point
	CBasePoint* SelectShape(CPoint point);
	// change the selected shape's position in the drawing order
	BOOL ChangeOrder(int code);
	// delete the selected shape
	BOOL DeleteSelected();

	// set the pattern for the selected shape
	void SetPatternForSelected(UINT Pattern_ID);


// overrides
	// classwizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPainterDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
	//}}AFX_VIRTUAL

// implementation
public:
	virtual ~CPainterDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// generated message map functions
protected:
	//{{AFX_MSG(CPainterDoc)
	afx_msg void OnFilePageproperty();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// microsoft visual c++ inserts declarations before this line

#endif // end include guard
