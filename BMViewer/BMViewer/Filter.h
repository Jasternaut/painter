// filter.h: interface of cfilter and its derived classes
// copyright alexey polyakov 2002
/////////////////////////////////////////////////////////////////////////////
#ifndef _FILTER_INCLUDED
#define _FILTER_INCLUDED

class CRaster;
// base class for image filters
class CFilter
{
protected:
	CRaster *m_pSourceBM;
	CRaster *m_pDestBM;
public:
	// set the source and destination bitmaps
	void SetBuffers( CRaster *pSource, CRaster *pDest=NULL)
		{	m_pSourceBM=pSource;	m_pDestBM=pDest;};
	// transform one pixel
	virtual BOOL TransformPix(LONG x, LONG y){ return FALSE;};
};

// per-pixel filter that uses lookup tables
class CDotFilter: public CFilter
{
protected:
	 // lookup table for each color channel
	BYTE BGRTransTable[3][256];
public:
	// transform one pixel
	BOOL TransformPix(LONG x, LONG y);
};

// histogram range adjustment
class CHistogram: public  CDotFilter
{
public:
	BOOL Init(int offset_b, int offset_t);
};

// brightness and contrast adjustment
class CBrightCont: public  CDotFilter
{
public:
	BOOL Init(int b_offset, int c_offset);
};


// color inversion
class CInvertColors: public  CDotFilter
{
public:
	CInvertColors();
};

// emboss effect
class CEmboss: public  CDotFilter
{
public:
	BOOL TransformPix(LONG x, LONG y);
};

// base class for matrix filters
class CMatrixFilter: public CFilter
{
protected:
	int m_rangX; // matrix width
	int m_rangY;
	const int *m_pMatrix; // pointer to matrix coefficients
public:
	// transform one pixel
	BOOL TransformPix(LONG x, LONG y);
};

class CBlur: public CMatrixFilter
{
public:
	CBlur();
};

class CContour: public CMatrixFilter
{
public:
	CContour();
};


class CSharp: public CMatrixFilter
{
public:
	CSharp();
	BOOL TransformPix(LONG x, LONG y);
};

class CDeNoise: public CMatrixFilter
{

public:
	double m_dK;
	int m_nWhatToDo;

	CDeNoise();
	BOOL TransformPix(LONG x, LONG y);
};

#endif