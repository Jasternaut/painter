// ���� Shapes.h
////////////////////////////////////////////////////
//����� ������� �����
#define MOVE_STEP 100
#define ROTATE_STEP 5
#define SHIFT_HOLD	1
#define CTRL_HOLD	2

class CBasePoint: public CPoint, public CObject
{
 	DECLARE_SERIAL(CBasePoint)
	CPen	m_Pen;	// ����
	CBrush	m_Brush;// �����
protected:
	// ����� ������������
	virtual void Serialize(CArchive& ar);
	// �������������� �������� ����������
	virtual BOOL PrepareDC(CDC *pDC);
	// ������������� �������� ����������
	virtual BOOL RestoreDC(CDC *pDC);
public:
	// ������
	WORD		m_wSize;			//������ ������
	int			m_iPenStyle;		//����� �����
	int			m_iPenWidth;		//������ �����
	COLORREF	m_rgbPenColor;		//���� �����
	int			m_iBrushStyle;		//����� �������
	COLORREF	m_rgbBrushColor;	//���� �������
	DWORD		m_dwPattern_ID;		//������������� ������� �������
public:		
	// ������������
	CBasePoint();				//����������� ��� ����������
	CBasePoint(int x, int y, WORD s);	//����������� � �����������
	~CBasePoint(){};			//����������
	// ������
	// ���������� ������ �� ������
	virtual void Show(CDC *pDC);
	// �������� ������� �������
	virtual void GetRegion(CRgn &Rgn);
	// ������������� ��������� �����
	virtual BOOL SetPen(COLORREF color, int width =1, int style=PS_SOLID);
	// ������������� ��������� �������
	virtual BOOL SetBrush(COLORREF color, DWORD pattern =0, int style=-1);
	// ��������� �������������� �� ���������
	virtual void Transform(const CPoint &point0, double ang, int a, int b);
	// ������� �� ������� �������
	virtual BOOL OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags, UINT nMyFlags); 
};

////////////////////////////////////////////////////
//����� �������
class CSquare: public CBasePoint
{
 	DECLARE_SERIAL(CSquare)   
 protected:  
	 // ����� ������������
	void Serialize(CArchive& ar);
 public:		
	// ������������
	CSquare(int x, int y, WORD s);
	CSquare();
	~CSquare(){};
//������
	// ���������� ������ �� ������
	void Show(CDC *pDC);
	// �������� ������� �������
	void GetRegion(CRgn &Rgn);
};

// rounded rectangle shape class
class CRoundRect: public CBasePoint
{
	DECLARE_SERIAL(CRoundRect)
protected:
	// serialization function
	void Serialize(CArchive& ar);
public:
	// width of rounded rectangle
	WORD m_wWidth;
	// height of rounded rectangle
	WORD m_wHeight;
	// corner roundness diameter
	WORD m_wCorner;

	// constructors and destructor
	CRoundRect();
	CRoundRect(int x, int y, WORD w, WORD h, WORD corner = 20);
	~CRoundRect() {}

	// show rounded rectangle on device context
	void Show(CDC* pDC);
	// get bounding region of shape
	void GetRegion(CRgn& Rgn);
	// spatial transformation
	void Transform(const CPoint& point0, double ang, int a, int b);
};

// ellipse shape class
class CEllipse: public CBasePoint
{
	DECLARE_SERIAL(CEllipse)
protected:
	// serialization function
	void Serialize(CArchive& ar);
public:
	// horizontal radius
	WORD m_wRadiusX;
	// vertical radius
	WORD m_wRadiusY;

	// constructors and destructor
	CEllipse();
	CEllipse(int x, int y, WORD rx, WORD ry);
	~CEllipse() {}

	// show ellipse on device context
	void Show(CDC* pDC);
	// get bounding region of shape
	void GetRegion(CRgn& Rgn);
	// spatial transformation
	void Transform(const CPoint& point0, double ang, int a, int b);
};

////////////////////////////////////////////////////
//����� �������
class CPolygon: public CBasePoint
{
 	DECLARE_SERIAL(CPolygon)   
	BOOL	m_bPolygon;	// ����� ���������: 
	// TRUE - ����������� �������,
	// FALSE - ������� ������. ���, ������� ������. ���, ������� �����. ��! 

 protected:  
	 // ����� ������������
	void Serialize(CArchive& ar);
 public:
	 // ������������ ������ �����-������
	 CArray <CPoint, CPoint> m_PointsArray;
		
	// ������������
	 CPolygon();
	~CPolygon();
//������
	// ���������� ������ �� ������
	void Show(CDC *pDC);
	// �������� ������� �������
	void GetRegion(CRgn &Rgn);
	// ������������� ����� ��������� ��������
	void SetPolygon(BOOL p) {m_bPolygon=p;};
	// ��������� �������������� �� ���������
	void Transform(const CPoint &point0, double ang, int a, int b);
	// transform position by angle and translation offsets
	void TransformPosition(double ang, int dx, int dy);
};

class CSpline: public CPolygon
{
	DECLARE_SERIAL(CSpline)
protected:
	void Serialize(CArchive& ar);
public:
	CSpline();
	void Show(CDC* pDC);
	void GetRegion(CRgn& Rgn);
};

class CRasterImage: public CBasePoint
{
	DECLARE_SERIAL(CRasterImage)
protected:
	CBitmap m_bitmap;
	UINT m_bitmapId;
	int m_width;
	int m_height;
	void Serialize(CArchive& ar);
	BOOL LoadBitmapResource();
public:
	CRasterImage();
	CRasterImage(int x, int y);
	void Show(CDC* pDC);
	void GetRegion(CRgn& Rgn);
};

////////////////////////////////////////////////////
// 3D �����
struct POINT3D
{
	double x, y, z;
}; 

//���������  ���������� �����
struct  Perspective
{
	POINT3D	O;					// �����, ������ ������� ��������� �������
	double	rho, theta, phi,	// �������� ���������� ����� ���������� (E)
			d;					// ���������� �� E �� ������
	WORD	with_perspective;   // 1- ���. ������������� ��������������; 0-����.
	LONG	dx, dy;				// �������� �������� �� ������
};

////////////////////////////////////////////////////
//����� C3DPolygon
//
class C3DPolygon: public CPolygon
{
 	DECLARE_SERIAL(C3DPolygon)   
 protected:  	// ����� ������������	
	void Serialize(CArchive& ar);
 public:		
 	// ������������
	 C3DPolygon(){};
	 ~C3DPolygon(){};
// ������
	// ������������ ������ �����-������ � ������� �����������
	CArray <POINT3D, POINT3D> m_3DPointsArray;	
// ������		
	// �������� �����
	void AddPoint(POINT3D point) {m_3DPointsArray.Add(point);};
	// ������ �������� ���������
	void MakeProjection(Perspective P); 
};


////////////////////////////////////////////////////
//����� C3DShape
class C3DShape: public CBasePoint
{
 	DECLARE_SERIAL(C3DShape)   
 protected:  	// ����������� ����� ������������	
	void Serialize(CArchive& ar);
	
 public:		
	//������������
	C3DShape();
	~C3DShape();
//������
	Perspective m_Percpective; //��������� ������
	CTypedPtrList<CObList, C3DPolygon*> m_PtrPolygonList; // ������ ���������� �� ��������
//������
	// ������ ��������
	void MakeProjection();
	// ����������� ������ �� ������
	void Show(CDC *pDC);
	// �������� ������� �������
	void GetRegion(CRgn &Rgn);
	// �������� �������
	void AddPolygon(C3DPolygon *pPolygon);
	// ������� �� ������� �������
	BOOL OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags, UINT nMyFlags);
};

/////////////////////////////////////////////////////////////////////////////////
// ���������� ������� ��� ������ � �������������,
// �� �������, ��-��������, ���� �� ������� ����� C3DSurface

// ��������� ����� ����������� (����� ������) �����������,
// �������� �������� ����� POINT3D � ����������,
// �������� ��������� level (������� �� Z)
// ���������:
// pShape - ��������� �� ���������� ������, ���� ����� ��������� �������
// pSur - ��������� �� ������ �����, �������� ����������
// x_size, y_size - ������ ������� �����
// level - ������� ������� ���������
// color - ���� ����� �����������  
// ������������ ��������:
// 0 - �������
// 1 - �����
int AddRsection(C3DShape *pShape, POINT3D *pSur, int x_size, int y_size, double level,  COLORREF color);

// ��������� ����� ����������� ����������,
// ��������� ����� ������� � ����������,
// �������� ��������� level (������� �� Z)
// ���������:
// p3DPolygon - ��������� �� �������, ���� ����� ��������� ����� �����������
// pP1, pP2, pP3 - ��������� �� ������, �������� �����������
// level - ������� ������� ���������
void AddTriangleSection(C3DPolygon *p3DPolygon, POINT3D *pP1, POINT3D *pP2, POINT3D *pP3, double level);

// � ��� ������� ������ ����� �������� �����������

// ������������ ���������� x,y ����� ����������� ������� pP1, pP2 � ������������ level
int CutCross(double level, POINT3D *pP1, POINT3D *pP2, double &x, double &y);
// ������������ ���������� ����� ����� �������
double Dist(POINT3D *pP1, POINT3D* pP2);