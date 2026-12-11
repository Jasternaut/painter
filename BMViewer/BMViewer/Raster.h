// raster.h: interface of the craster class
// copyright alexey polyakov 2002-2003
/////////////////////////////////////////////////////////////////////////////
#ifndef _RASTER_INCLUDED
#define _RASTER_INCLUDED
// calculate the number of bytes in a dib row, aligned to a dword
// width is the row width in pixels; bpp is the number of bits per pixel
#define BYTESPERLINE(Width, BPP) ((WORD)((((DWORD)(Width) * \
(DWORD)(BPP) + 31) >> 5)) << 2) 

enum RasterInterpolationMode
{
	RASTER_INTERPOLATION_NEAREST = 1001,
	RASTER_INTERPOLATION_LINEAR = 1002,
	RASTER_INTERPOLATION_SPLINE = 1003
};

class CRaster
{
	LPBITMAPINFO		m_pBMI;   		// pointer to bitmap information
	PBYTE				m_pData;		// pointer to pixel data
public:
	CRaster();
	~CRaster();
	void Clear(); // clear bitmap data
	// bitmap information
	LPBITMAPINFO GetBMInfoPtr(){return m_pBMI;}	// get bitmap information
	RGBQUAD* GetBMColorTabPtr();				// get the color table
	LONG GetBMWidth(); 							// get the width in pixels
	LONG GetBMHeight();							// get the height in pixels
	
	BYTE* GetBMDataPtr(){return m_pData;};		// get pixel data
	BYTE* GetPixPtr(LONG x, LONG y);			// get a pixel pointer

	// file operations
	BOOL LoadBMP(CString FileName);
	// draw a dib to a device context
	// x and y set the destination position
	// cx and cy set the destination size
	// x0 and y0 set the source position
	// cx0 and cy0 set the source size
	// str_mode sets the scaling mode
	// rop sets the raster operation
	void DrawBitmap(CDC *pDC, LONG x=0, LONG y=0, LONG cx=0, LONG cy=0,
								 	LONG x0=0, LONG y0=0, LONG cx0=0, LONG cy0=0, int str_mode=RASTER_INTERPOLATION_NEAREST, DWORD rop=SRCCOPY);
	// draw a scaled dib at the given position
	void DrawBitmap(CDC *pDC, LONG x, LONG y, double scale, int str_mode=RASTER_INTERPOLATION_NEAREST, DWORD rop=SRCCOPY);
	
	// save a bmp file
	BOOL SaveBMP(CString FileName);
	// create a copy
	BOOL CreateCopy(CRaster *pOrg);
	BOOL CreateScaled(CRaster *pScaled, LONG width, LONG height, int mode) const;
	// create a bitmap with matching dimensions and format
	BOOL CreateCompatible(LPBITMAPINFO pBMI, LONG width=0, LONG height=0);
	// calculate the image histogram
	BOOL GetHistogham(DWORD *pHist, int Range);
};
#endif