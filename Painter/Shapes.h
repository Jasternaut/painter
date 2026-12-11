// shapes.h
////////////////////////////////////////////////////
// shape configuration
#define MOVE_STEP 100
#define ROTATE_STEP 5
#define SHIFT_HOLD	1
#define CTRL_HOLD	2

class CBasePoint: public CPoint, public CObject
{
 	DECLARE_SERIAL(CBasePoint)
	CPen	m_Pen;	// pen
	CBrush	m_Brush;// brush
protected:
	// serialization
	virtual void Serialize(CArchive& ar);
	// save the device context state and select shape objects
	virtual BOOL PrepareDC(CDC *pDC);
	// restore the device context state
	virtual BOOL RestoreDC(CDC *pDC);
public:
	// shape properties
	WORD		m_wSize;			// shape size
	int			m_iPenStyle;		// pen style
	int			m_iPenWidth;		// pen width
	COLORREF	m_rgbPenColor;		// pen color
	int			m_iBrushStyle;		// brush style
	COLORREF	m_rgbBrushColor;	// brush color
	DWORD		m_dwPattern_ID;		// brush pattern id
public:		
	// constructors and destructor
	CBasePoint();				// default constructor
	CBasePoint(int x, int y, WORD s);	// constructor with position and size
	~CBasePoint(){};			// destructor
	// drawing and interaction
	// draw the shape
	virtual void Show(CDC *pDC);
	// get the shape region
	virtual void GetRegion(CRgn &Rgn);
	// set the pen properties
	virtual BOOL SetPen(COLORREF color, int width =1, int style=PS_SOLID);
	// set the brush properties
	virtual BOOL SetBrush(COLORREF color, DWORD pattern =0, int style=-1);
	// transform the shape
	virtual void Transform(const CPoint &point0, double ang, int a, int b);
	// handle a key press
	virtual BOOL OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags, UINT nMyFlags); 
};

////////////////////////////////////////////////////
// square shape
class CSquare: public CBasePoint
{
 	DECLARE_SERIAL(CSquare)   
 protected:  
	 // serialization
	void Serialize(CArchive& ar);
 public:		
	// constructors
	CSquare(int x, int y, WORD s);
	CSquare();
	~CSquare(){};
// drawing and interaction
	// draw the shape
	void Show(CDC *pDC);
	// get the shape region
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
// polygon shape
class CPolygon: public CBasePoint
{
 	DECLARE_SERIAL(CPolygon)   
	BOOL	m_bPolygon;	// true for a closed polygon
	// false for an open polyline

 protected:  
	 // serialization
	void Serialize(CArchive& ar);
 public:
	 // points that define the polygon or polyline
	 CArray <CPoint, CPoint> m_PointsArray;
		
	// constructors and destructor
	 CPolygon();
	~CPolygon();
// drawing and interaction
	// draw the shape
	void Show(CDC *pDC);
	// get the shape region
	void GetRegion(CRgn &Rgn);
	// set whether the shape is a closed polygon
	void SetPolygon(BOOL p) {m_bPolygon=p;};
	// transform the shape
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
// 3d shapes
struct POINT3D
{
	double x, y, z;
}; 

// camera projection settings
struct  Perspective
{
	POINT3D	O;					// camera position
	double	rho, theta, phi,	// camera angles
			d;					// distance from the camera to the view plane
	WORD	with_perspective;   // enable perspective projection
	LONG	dx, dy;				// projection offset
};

////////////////////////////////////////////////////
// 3d polygon
//
class C3DPolygon: public CPolygon
{
 	DECLARE_SERIAL(C3DPolygon)   
	protected:	// serialization
	void Serialize(CArchive& ar);
 public:		
	// constructors
	 C3DPolygon(){};
	 ~C3DPolygon(){};
// 3d points and projection
	// points that define the 3d polygon
	CArray <POINT3D, POINT3D> m_3DPointsArray;	
// operations
	// add a point
	void AddPoint(POINT3D point) {m_3DPointsArray.Add(point);};
	// project the polygon onto the view plane
	void MakeProjection(Perspective P); 
};


////////////////////////////////////////////////////
// 3d shape
class C3DShape: public CBasePoint
{
 	DECLARE_SERIAL(C3DShape)   
	protected:	// serialization
	void Serialize(CArchive& ar);
	
 public:		
	// constructors and destructor
	C3DShape();
	~C3DShape();
	Perspective m_Percpective; // camera settings
	CTypedPtrList<CObList, C3DPolygon*> m_PtrPolygonList; // polygons that make up the shape
// operations
	// project all polygons
	void MakeProjection();
	// draw the shape
	void Show(CDC *pDC);
	// get the shape region
	void GetRegion(CRgn &Rgn);
	// add a polygon
	void AddPolygon(C3DPolygon *pPolygon);
	// handle a key press
	BOOL OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags, UINT nMyFlags);
};

/////////////////////////////////////////////////////////////////////////////////
// build a 3d contour section from a surface grid

// interpolate grid edges where they cross the contour level
// pShape is the shape that receives the contour polygons
// pSur is the surface point array
// x_size and y_size are the grid dimensions
// level is the contour height
// color is the contour line color
// returns zero on failure and one on success
int AddRsection(C3DShape *pShape, POINT3D *pSur, int x_size, int y_size, double level,  COLORREF color);

// add the intersections between a triangle and a contour level
// p3DPolygon receives the intersection points
// pP1, pP2, and pP3 define the triangle
// level is the contour height
void AddTriangleSection(C3DPolygon *p3DPolygon, POINT3D *pP1, POINT3D *pP2, POINT3D *pP3, double level);

// geometry helpers

// find where a 3d segment crosses the contour level
int CutCross(double level, POINT3D *pP1, POINT3D *pP2, double &x, double &y);
// calculate the distance between two 3d points
double Dist(POINT3D *pP1, POINT3D* pP2);