// Raster.cpp : implementation of the CRaster class
// (C) Alexey Polyakov 2002
////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Raster.h"
#include <cmath>
#include <limits>
#include <new>

CRaster::CRaster()
{
	m_pData=NULL;
	m_pBMI=NULL;
}

CRaster::~CRaster()
{
	Clear();
};

void CRaster::Clear()
{

	if(m_pData!=NULL) delete[] m_pData; 
	m_pData=NULL;

	if(m_pBMI!=NULL) delete[] m_pBMI; 
	m_pBMI=NULL;
	
}; 

RGBQUAD* CRaster::GetBMColorTabPtr()
{
	return(LPRGBQUAD)(((BYTE*)(m_pBMI))+sizeof(BITMAPINFOHEADER));
};


LONG CRaster::GetBMWidth()
{
	if(m_pBMI==NULL) return 0;
	return m_pBMI->bmiHeader.biWidth;
};

LONG CRaster::GetBMHeight()
{
	if(m_pBMI==NULL) return 0;
	LONG height = m_pBMI->bmiHeader.biHeight;
	if(height == (std::numeric_limits<LONG>::min)()) return 0;
	return height < 0 ? -height : height;
};

BYTE* CRaster::GetPixPtr(LONG x, LONG y)
{
	if(	x<0 || x>= m_pBMI->bmiHeader.biWidth ||
		y<0 || y>= GetBMHeight() ||
		m_pData == NULL)
		return NULL;
	return (m_pData+(BYTESPERLINE(m_pBMI->bmiHeader.biWidth, m_pBMI->bmiHeader.biBitCount)*y +
			x*m_pBMI->bmiHeader.biBitCount/8));
};

struct RasterPixel
{
	double red;
	double green;
	double blue;
};

static BOOL ReadRasterPixel(const BITMAPINFO* pBMI, const BYTE* pData,
	LONG height, size_t stride, LONG x, LONG y, RasterPixel& pixel)
{
	const BITMAPINFOHEADER& header = pBMI->bmiHeader;
	LONG storedY = header.biHeight > 0 ? height - 1 - y : y;
	const BYTE* row = pData + stride * storedY;
	BYTE red = 0;
	BYTE green = 0;
	BYTE blue = 0;
	WORD value16;
	DWORD value32;
	UINT index = 0;

	switch(header.biBitCount)
	{
	case 1:
		index = (row[x / 8] >> (7 - (x % 8))) & 1;
		break;
	case 4:
		index = (x % 2 == 0) ? (row[x / 2] >> 4) : (row[x / 2] & 0x0F);
		break;
	case 8:
		index = row[x];
		break;
	case 16:
		memcpy(&value16, row + x * 2, sizeof(value16));
		red = (BYTE)((((value16 >> 10) & 0x1F) * 255 + 15) / 31);
		green = (BYTE)((((value16 >> 5) & 0x1F) * 255 + 15) / 31);
		blue = (BYTE)(((value16 & 0x1F) * 255 + 15) / 31);
		break;
	case 24:
		blue = row[x * 3];
		green = row[x * 3 + 1];
		red = row[x * 3 + 2];
		break;
	case 32:
		memcpy(&value32, row + x * 4, sizeof(value32));
		blue = (BYTE)(value32 & 0xFF);
		green = (BYTE)((value32 >> 8) & 0xFF);
		red = (BYTE)((value32 >> 16) & 0xFF);
		break;
	default:
		return FALSE;
	}

	if(header.biBitCount <= 8)
	{
		UINT colorCount = header.biClrUsed;
		if(colorCount == 0) colorCount = 1U << header.biBitCount;
		if(index >= colorCount) return FALSE;
		const RGBQUAD* pColors = (const RGBQUAD*)((const BYTE*)pBMI + header.biSize);
		red = pColors[index].rgbRed;
		green = pColors[index].rgbGreen;
		blue = pColors[index].rgbBlue;
	}

	pixel.red = red;
	pixel.green = green;
	pixel.blue = blue;
	return TRUE;
}

static double CubicSplineWeight(double distance)
{
	distance = ::fabs(distance);
	if(distance < 1.0)
		return 1.5 * distance * distance * distance -
			2.5 * distance * distance + 1.0;
	if(distance < 2.0)
		return -0.5 * distance * distance * distance +
			2.5 * distance * distance - 4.0 * distance + 2.0;
	return 0.0;
}

BOOL CRaster::CreateScaled(CRaster* pScaled, LONG width, LONG height, int mode) const
{
	if(pScaled == NULL || pScaled == this || m_pBMI == NULL || m_pData == NULL ||
		width <= 0 || height <= 0 ||
		(mode != RASTER_INTERPOLATION_NEAREST &&
		 mode != RASTER_INTERPOLATION_LINEAR &&
		 mode != RASTER_INTERPOLATION_SPLINE))
		return FALSE;

	const BITMAPINFOHEADER& sourceHeader = m_pBMI->bmiHeader;
	LONG sourceWidth = sourceHeader.biWidth;
	long long signedHeight = sourceHeader.biHeight;
	if(signedHeight == 0 || signedHeight == (std::numeric_limits<LONG>::min)())
		return FALSE;
	LONG sourceHeight = (LONG)(signedHeight < 0 ? -signedHeight : signedHeight);
	if(sourceWidth <= 0 || sourceHeight <= 0 || sourceHeader.biCompression != BI_RGB)
		return FALSE;

	WORD bitCount = sourceHeader.biBitCount;
	if(bitCount != 1 && bitCount != 4 && bitCount != 8 && bitCount != 16 &&
		bitCount != 24 && bitCount != 32)
		return FALSE;
	if(bitCount <= 8 && sourceHeader.biClrUsed > (1U << bitCount))
		return FALSE;

	if((size_t)sourceWidth > ((std::numeric_limits<size_t>::max)() - 31) / bitCount ||
		(size_t)width > ((std::numeric_limits<size_t>::max)() - 31) / 24)
		return FALSE;
	size_t sourceStride = ((((size_t)sourceWidth * bitCount + 31) / 32) * 4);
	size_t outputStride = ((((size_t)width * 24 + 31) / 32) * 4);
	if(outputStride > (size_t)512 * 1024 * 1024 / (size_t)height)
		return FALSE;
	size_t outputSize = outputStride * height;
	if(outputSize > (size_t)(std::numeric_limits<DWORD>::max)())
		return FALSE;

	pScaled->Clear();
	pScaled->m_pBMI = (LPBITMAPINFO)new(std::nothrow) BYTE[sizeof(BITMAPINFOHEADER)];
	if(pScaled->m_pBMI == NULL) return FALSE;
	memset(pScaled->m_pBMI, 0, sizeof(BITMAPINFOHEADER));
	pScaled->m_pData = new(std::nothrow) BYTE[outputSize];
	if(pScaled->m_pData == NULL)
	{
		pScaled->Clear();
		return FALSE;
	}
	memset(pScaled->m_pData, 0, outputSize);

	BITMAPINFOHEADER& outputHeader = pScaled->m_pBMI->bmiHeader;
	outputHeader.biSize = sizeof(BITMAPINFOHEADER);
	outputHeader.biWidth = width;
	outputHeader.biHeight = height;
	outputHeader.biPlanes = 1;
	outputHeader.biBitCount = 24;
	outputHeader.biCompression = BI_RGB;
	outputHeader.biSizeImage = (DWORD)outputSize;
	outputHeader.biXPelsPerMeter = sourceHeader.biXPelsPerMeter;
	outputHeader.biYPelsPerMeter = sourceHeader.biYPelsPerMeter;

	for(LONG y = 0; y < height; ++y)
	{
		double sourceY = ((double)y + 0.5) * sourceHeight / height - 0.5;
		BYTE* outputRow = pScaled->m_pData + outputStride * (height - 1 - y);
		for(LONG x = 0; x < width; ++x)
		{
			double sourceX = ((double)x + 0.5) * sourceWidth / width - 0.5;
			RasterPixel result = { 0.0, 0.0, 0.0 };
			if(mode == RASTER_INTERPOLATION_NEAREST)
			{
				LONG sampleX = (LONG)::floor(sourceX + 0.5);
				LONG sampleY = (LONG)::floor(sourceY + 0.5);
				if(sampleX < 0) sampleX = 0;
				if(sampleX >= sourceWidth) sampleX = sourceWidth - 1;
				if(sampleY < 0) sampleY = 0;
				if(sampleY >= sourceHeight) sampleY = sourceHeight - 1;
				if(!ReadRasterPixel(m_pBMI, m_pData, sourceHeight,
					sourceStride, sampleX, sampleY, result))
				{
					pScaled->Clear();
					return FALSE;
				}
			}
			else if(mode == RASTER_INTERPOLATION_LINEAR)
			{
				if(sourceX < 0.0) sourceX = 0.0;
				if(sourceY < 0.0) sourceY = 0.0;
				if(sourceX > sourceWidth - 1) sourceX = sourceWidth - 1;
				if(sourceY > sourceHeight - 1) sourceY = sourceHeight - 1;
				LONG x0 = (LONG)::floor(sourceX);
				LONG y0 = (LONG)::floor(sourceY);
				LONG x1 = x0 + 1 < sourceWidth ? x0 + 1 : x0;
				LONG y1 = y0 + 1 < sourceHeight ? y0 + 1 : y0;
				double dx = sourceX - x0;
				double dy = sourceY - y0;
				RasterPixel p00, p10, p01, p11;
				if(!ReadRasterPixel(m_pBMI, m_pData, sourceHeight, sourceStride, x0, y0, p00) ||
					!ReadRasterPixel(m_pBMI, m_pData, sourceHeight, sourceStride, x1, y0, p10) ||
					!ReadRasterPixel(m_pBMI, m_pData, sourceHeight, sourceStride, x0, y1, p01) ||
					!ReadRasterPixel(m_pBMI, m_pData, sourceHeight, sourceStride, x1, y1, p11))
				{
					pScaled->Clear();
					return FALSE;
				}
				result.red = (p00.red * (1.0 - dx) + p10.red * dx) * (1.0 - dy) +
					(p01.red * (1.0 - dx) + p11.red * dx) * dy;
				result.green = (p00.green * (1.0 - dx) + p10.green * dx) * (1.0 - dy) +
					(p01.green * (1.0 - dx) + p11.green * dx) * dy;
				result.blue = (p00.blue * (1.0 - dx) + p10.blue * dx) * (1.0 - dy) +
					(p01.blue * (1.0 - dx) + p11.blue * dx) * dy;
			}
			else
			{
				LONG baseX = (LONG)::floor(sourceX);
				LONG baseY = (LONG)::floor(sourceY);
				double totalWeight = 0.0;
				for(LONG sampleY = baseY - 1; sampleY <= baseY + 2; ++sampleY)
				{
					LONG boundedY = sampleY;
					if(boundedY < 0) boundedY = 0;
					if(boundedY >= sourceHeight) boundedY = sourceHeight - 1;
					double weightY = CubicSplineWeight(sourceY - sampleY);
					for(LONG sampleX = baseX - 1; sampleX <= baseX + 2; ++sampleX)
					{
						LONG boundedX = sampleX;
						if(boundedX < 0) boundedX = 0;
						if(boundedX >= sourceWidth) boundedX = sourceWidth - 1;
						double weight = weightY * CubicSplineWeight(sourceX - sampleX);
						RasterPixel sample;
						if(!ReadRasterPixel(m_pBMI, m_pData, sourceHeight,
							sourceStride, boundedX, boundedY, sample))
						{
							pScaled->Clear();
							return FALSE;
						}
						result.red += sample.red * weight;
						result.green += sample.green * weight;
						result.blue += sample.blue * weight;
						totalWeight += weight;
					}
				}
				if(totalWeight != 0.0)
				{
					result.red /= totalWeight;
					result.green /= totalWeight;
					result.blue /= totalWeight;
				}
			}

			BYTE* outputPixel = outputRow + x * 3;
			outputPixel[0] = (BYTE)(result.blue < 0.0 ? 0 : result.blue > 255.0 ? 255 : result.blue + 0.5);
			outputPixel[1] = (BYTE)(result.green < 0.0 ? 0 : result.green > 255.0 ? 255 : result.green + 0.5);
			outputPixel[2] = (BYTE)(result.red < 0.0 ? 0 : result.red > 255.0 ? 255 : result.red + 0.5);
		}
	}
	return TRUE;
}

BOOL CRaster::LoadBMP(CString FileName)
{
	//�������
	Clear();
	//��������� ����
	CFile File;
	if(!File.Open(FileName, CFile::modeRead)) return FALSE; 
	
	////////////////////////////////////////////////////////
	//��������� �����������
	//��������� ��������� �����. ��� ���� ��� ������ � ���������
	//������ ������
	BITMAPFILEHEADER	FI;
	File.Read(&FI, sizeof(BITMAPFILEHEADER));
	
	//��������� Windows Bitmap ����������� ?
	if(FI.bfType!=0x4D42)
	{ File.Close(); return FALSE;}

	//������� �������
	File.Seek(sizeof(BITMAPFILEHEADER), CFile::begin);
	
	//�������, ��� ��� �� ��������� ����� �� ������ ��������� ������
	//���� BITMAPINFO
	//�������� ������ ��� ���������
	m_pBMI=(LPBITMAPINFO)new BYTE[FI.bfOffBits-sizeof(BITMAPFILEHEADER)];
	if(m_pBMI==NULL) { File.Close(); return FALSE;}
	//������ BITMAPINFO 
	File.Read(m_pBMI, FI.bfOffBits-sizeof(BITMAPFILEHEADER));
	
	//����� �������� ������ � ��������� �������
	if(m_pBMI->bmiHeader.biCompression!=0) 
		{ File.Close(); return FALSE;}

	//������� � ������ ������
	File.Seek(FI.bfOffBits, CFile::begin);
	//�������� ������ ��� ������
	//������ �������
	if(m_pBMI->bmiHeader.biSizeImage==0)
		m_pBMI->bmiHeader.biSizeImage=BYTESPERLINE(	m_pBMI->bmiHeader.biWidth,
														m_pBMI->bmiHeader.biBitCount)*
														GetBMHeight();	

	m_pData= new BYTE[m_pBMI->bmiHeader.biSizeImage]; 
	if(m_pData==NULL) { File.Close(); return FALSE;}
	//������ ������ 
	File.Read(m_pData, m_pBMI->bmiHeader.biSizeImage);

	File.Close();
	return TRUE;
};


void CRaster::DrawBitmap(CDC *pDC,	LONG x/*=0*/, LONG y/*=0*/, LONG cx/*=0*/, LONG cy/*=0*/,
									LONG x0/*=0*/, LONG y0/*=0*/, LONG cx0/*=0*/, LONG cy0/*=0*/,
									int str_mode/*=COLORONCOLOR*/, DWORD rop /*=SRCCOPY*/)
{
	if(m_pBMI==NULL || m_pData==NULL) return;
	//������� �� ������ - �������� � ��������
	if(cx==0) cx=GetBMWidth();
	if(cy==0) cy=GetBMHeight();
	
	if(cx0==0) cx0=GetBMWidth();
	if(cy0==0) cy0=GetBMHeight();
	if(str_mode == RASTER_INTERPOLATION_NEAREST ||
		str_mode == RASTER_INTERPOLATION_LINEAR ||
		str_mode == RASTER_INTERPOLATION_SPLINE)
	{
		if(x0 == 0 && y0 == 0 && cx0 == GetBMWidth() && cy0 == GetBMHeight())
		{
			CRaster scaled;
			if(CreateScaled(&scaled, cx, cy, str_mode))
			{
				scaled.DrawBitmap(pDC, x, y, cx, cy, 0, 0, cx, cy, COLORONCOLOR, rop);
				return;
			}
		}
		str_mode = COLORONCOLOR;
	}
	HDC  hdc=pDC->GetSafeHdc();
	if(hdc==NULL) return;
	// ��������� ������ ���������������
	int oldStretchMode=pDC->SetStretchBltMode(str_mode);
	::StretchDIBits(hdc,
		x, 	y,	cx,	cy,			// ������� ����������
		x0, y0,	cx0, cy0,		// ������ � ������ ���������� �����������
		m_pData,				// ������
		m_pBMI,					// ���������
		DIB_RGB_COLORS,			// �����
		rop);					// ��� ���
	if(oldStretchMode!=0)
		pDC->SetStretchBltMode(oldStretchMode);
};

void CRaster::DrawBitmap(CDC *pDC,	LONG x, LONG y, double scale,
						 int str_mode/*=COLORONCOLOR*/, DWORD rop /*=SRCCOPY*/)
{
	if(m_pBMI==NULL || m_pData==NULL) return;
	
	LONG x0=0, y0=0;
	
	LONG cx0=GetBMWidth();
	LONG cy0=GetBMHeight();

	LONG cx=static_cast<LONG>(scale*cx0+0.5);
	LONG cy=static_cast<LONG>(scale*cy0+0.5);

	DrawBitmap(pDC,	x, y, cx, cy, x0, y0, cx0, cy0, str_mode, rop);
};


BOOL CRaster::SaveBMP(CString FileName)
{
	//��������� ����
	CFile File;
	if(!File.Open(FileName, CFile::modeCreate|CFile::modeWrite)) return FALSE; 
	
	////////////////////////////////////////////////////////
	//���������� �����������
	//�������� ������ ��������� ������ ������ � �������� ������
	DWORD SizeOfBMI= (DWORD)m_pBMI->bmiHeader.biSize + 
	m_pBMI->bmiHeader.biClrUsed*sizeof(RGBQUAD);
	
	// ��������� �����
	BITMAPFILEHEADER	FI;
	// ������������� ���� ����� BMP: 0x42 = "B" 0x4d = "M"  
    FI.bfType = 0x4d42;        
    // ������ ����� ����� ������ � ����������� � �������
    FI.bfSize = (DWORD) sizeof(BITMAPFILEHEADER) + SizeOfBMI + 
				m_pBMI->bmiHeader.biSizeImage; 
    FI.bfReserved1 = 0; 
    FI.bfReserved2 = 0; 
    // ��������� �������� �� ������ ��������� ������
    FI.bfOffBits = (DWORD) sizeof(BITMAPFILEHEADER) + SizeOfBMI; 
	// ���������� ��������� ����� 
	File.Write(&FI, sizeof(BITMAPFILEHEADER));
	
		
	//���������� BITMAPINFO ������ � �������� ������
	File.Write(m_pBMI, SizeOfBMI);
	
	//������ 
	File.Write(m_pData, m_pBMI->bmiHeader.biSizeImage);
	
	File.Close();
	return TRUE;
};

BOOL CRaster::CreateCopy(CRaster *pOrg)
{
	Clear();
	if(!pOrg) return FALSE;

	LPBITMAPINFO pOrgBMI=pOrg->GetBMInfoPtr();
	//�������� ������ ��������� ������ ������ � �������� ������
	DWORD SizeOfBMI= (DWORD)pOrgBMI->bmiHeader.biSize + 
	pOrgBMI->bmiHeader.biClrUsed*sizeof(RGBQUAD);

	// ������� ������ ��� ��������� ������
	m_pBMI=(LPBITMAPINFO)new BYTE[SizeOfBMI];
	if(!m_pBMI) return FALSE;
	// �������� ��������� ������
	memcpy(m_pBMI, pOrg->GetBMInfoPtr(), SizeOfBMI);

	// ������ ������� ������ ��� ������
	if(m_pBMI->bmiHeader.biSizeImage==0)
		m_pBMI->bmiHeader.biSizeImage=BYTESPERLINE(	m_pBMI->bmiHeader.biWidth,
														m_pBMI->bmiHeader.biBitCount)*
														pOrg->GetBMHeight();	
	// �������� ������ ��� ������
	m_pData= new BYTE[m_pBMI->bmiHeader.biSizeImage]; 
	if(!m_pData) return FALSE;

	// �������� ������
	memcpy(m_pData, pOrg->GetBMDataPtr(), m_pBMI->bmiHeader.biSizeImage);

	return TRUE;
};

BOOL CRaster::CreateCompatible(LPBITMAPINFO pBMI,	LONG width/*=0*/,
													LONG height/*=0*/)
{
	if(!pBMI) return FALSE;

	if(width==0)	width=pBMI->bmiHeader.biWidth;
	if(height==0)	height=pBMI->bmiHeader.biHeight;

	// ��������� ����� ������������ ����� � ��� ���������
	if( m_pBMI!=NULL &&							// ����������
		m_pBMI->bmiHeader.biWidth==width &&		// ������ �� �������
		m_pBMI->bmiHeader.biHeight==height &&	// � ������� ����� ���������
		m_pBMI->bmiHeader.biBitCount==pBMI->bmiHeader.biBitCount
		)
		return TRUE; // ����� � ��� ���������
	LONG absHeight = height;
	if(absHeight == (std::numeric_limits<LONG>::min)()) return FALSE;
	if(absHeight < 0) absHeight = -absHeight;
	WORD bitCount = pBMI->bmiHeader.biBitCount;
	if(width <= 0 || absHeight <= 0 || bitCount == 0 ||
		(size_t)width > ((std::numeric_limits<size_t>::max)() - 31) / bitCount)
		return FALSE;
	size_t stride = ((((size_t)width * bitCount + 31) / 32) * 4);
	if(stride > (std::numeric_limits<size_t>::max)() / (size_t)absHeight)
		return FALSE;
	size_t imageSize = stride * absHeight;
	if(imageSize > (size_t)(std::numeric_limits<DWORD>::max)())
		return FALSE;
	////////////////////////////////////////////////////////
	// ������� ����������� �����
	Clear();
	//�������� ������ ��������� ������ ������ � �������� ������
	DWORD SizeOfBMI= (DWORD) pBMI->bmiHeader.biSize + 
					  pBMI->bmiHeader.biClrUsed*sizeof(RGBQUAD);

 	// ������� ������ ��� ��������� ������
	m_pBMI=(LPBITMAPINFO)new BYTE[SizeOfBMI];
	if(!m_pBMI) return FALSE;
	
	// �������� ��������� ������
	memcpy(m_pBMI, pBMI, SizeOfBMI);

	// ������������� ������ 
	m_pBMI->bmiHeader.biWidth=width;
	m_pBMI->bmiHeader.biHeight=height;

	// set the image size from the absolute height
	m_pBMI->bmiHeader.biSizeImage=(DWORD)imageSize;
	// �������� ������ ��� ������
	m_pData= new BYTE[imageSize]; 
	if(!m_pData) return FALSE;

	return TRUE;
};

BOOL CRaster::GetHistogham(DWORD *pHist, int Range)
{
	// ����� �������� ������ � ������� RGB888
	if(m_pBMI->bmiHeader.biBitCount!=24) return FALSE;
	
	// ������� �������
	for(int i=0; i<Range; i++)
		pHist[i]=0;

	LONG DataStrLength=BYTESPERLINE(m_pBMI->bmiHeader.biWidth, m_pBMI->bmiHeader.biBitCount);
	BYTE *pCurPix=NULL;
	BYTE Brightness=0;
	for(int y=0, x=0; y<m_pBMI->bmiHeader.biHeight; y++)
		for(x=0; x<m_pBMI->bmiHeader.biWidth; x++)
	{
		// ����� �������
		pCurPix=m_pData+y*DataStrLength+x*3;
	
		// ������� �������������� ��� 0.3*Red+0.59*Green+0.11*Blue,
		// �� ���������� ������ �������� � ����� BMP, � ������� BGR 
		Brightness=(BYTE)((	0.11*(*pCurPix) + 
							0.59*(*(pCurPix+1))	+
							0.3*(*(pCurPix+2)))*Range/256);
		pHist[Brightness]+=1;
	}
	return TRUE;
};

