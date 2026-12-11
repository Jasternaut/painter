#include "BMViewer\stdafx.h"
#include "BMViewer\Raster.h"
#include <stdio.h>

static BOOL Check(BOOL condition, const char* message)
{
	if(!condition)
		printf("FAIL: %s\n", message);
	return condition;
}

static void Set24BitPixel(CRaster& raster, LONG x, LONG y, BYTE red, BYTE green, BYTE blue)
{
	LONG height = raster.GetBMHeight();
	LONG storedY = raster.GetBMInfoPtr()->bmiHeader.biHeight > 0 ? height - 1 - y : y;
	size_t stride = ((((size_t)raster.GetBMWidth() * 24 + 31) / 32) * 4);
	BYTE* pixel = raster.GetBMDataPtr() + stride * storedY + x * 3;
	pixel[0] = blue;
	pixel[1] = green;
	pixel[2] = red;
}

static BOOL Is24BitPixel(CRaster& raster, LONG x, LONG y, BYTE red, BYTE green, BYTE blue)
{
	LONG height = raster.GetBMHeight();
	LONG storedY = raster.GetBMInfoPtr()->bmiHeader.biHeight > 0 ? height - 1 - y : y;
	size_t stride = ((((size_t)raster.GetBMWidth() * 24 + 31) / 32) * 4);
	BYTE* pixel = raster.GetBMDataPtr() + stride * storedY + x * 3;
	return pixel[2] == red && pixel[1] == green && pixel[0] == blue;
}

static BOOL IsGrayPixel(CRaster& raster, LONG x, LONG y, BYTE value)
{
	LONG height = raster.GetBMHeight();
	LONG storedY = raster.GetBMInfoPtr()->bmiHeader.biHeight > 0 ? height - 1 - y : y;
	size_t stride = ((((size_t)raster.GetBMWidth() * 24 + 31) / 32) * 4);
	BYTE* pixel = raster.GetBMDataPtr() + stride * storedY + x * 3;
	return pixel[0] == value && pixel[1] == value && pixel[2] == value;
}

int main()
{
	if(!AfxWinInit(::GetModuleHandle(NULL), NULL, ::GetCommandLine(), 0))
		return 1;

	BOOL passed = TRUE;
	BITMAPINFO colorInfo;
	memset(&colorInfo, 0, sizeof(colorInfo));
	colorInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	colorInfo.bmiHeader.biWidth = 2;
	colorInfo.bmiHeader.biHeight = 2;
	colorInfo.bmiHeader.biPlanes = 1;
	colorInfo.bmiHeader.biBitCount = 24;
	colorInfo.bmiHeader.biCompression = BI_RGB;
	CRaster colorSource;
	passed &= Check(colorSource.CreateCompatible(&colorInfo, 2, 2), "create 24-bit source");
	Set24BitPixel(colorSource, 0, 0, 0, 0, 0);
	Set24BitPixel(colorSource, 1, 0, 255, 0, 0);
	Set24BitPixel(colorSource, 0, 1, 0, 255, 0);
	Set24BitPixel(colorSource, 1, 1, 0, 0, 255);

	CRaster nearest;
	passed &= Check(colorSource.CreateScaled(&nearest, 4, 4, RASTER_INTERPOLATION_NEAREST),
		"nearest-neighbor scales 24-bit input");
	passed &= Check(Is24BitPixel(nearest, 0, 0, 0, 0, 0) &&
		Is24BitPixel(nearest, 3, 0, 255, 0, 0) &&
		Is24BitPixel(nearest, 0, 3, 0, 255, 0) &&
		Is24BitPixel(nearest, 3, 3, 0, 0, 255), "nearest-neighbor preserves color corners");

	CRaster linear;
	passed &= Check(colorSource.CreateScaled(&linear, 4, 4, RASTER_INTERPOLATION_LINEAR),
		"linear interpolation scales 24-bit input");
	BYTE* center = linear.GetBMDataPtr() + 2 * 12 + 1 * 3;
	passed &= Check(center[2] >= 47 && center[2] <= 49 &&
		center[1] >= 47 && center[1] <= 49 && center[0] >= 15 && center[0] <= 17,
		"linear interpolation blends the four source colors");

	CRaster spline;
	passed &= Check(colorSource.CreateScaled(&spline, 4, 4, RASTER_INTERPOLATION_SPLINE),
		"cubic spline scales 24-bit input");
	passed &= Check(spline.GetBMWidth() == 4 && spline.GetBMHeight() == 4,
		"cubic spline creates the requested dimensions");

	struct IndexedBitmapInfo
	{
		BITMAPINFOHEADER header;
		RGBQUAD colors[2];
	} indexedInfo;
	memset(&indexedInfo, 0, sizeof(indexedInfo));
	indexedInfo.header.biSize = sizeof(BITMAPINFOHEADER);
	indexedInfo.header.biWidth = 2;
	indexedInfo.header.biHeight = 2;
	indexedInfo.header.biPlanes = 1;
	indexedInfo.header.biBitCount = 1;
	indexedInfo.header.biCompression = BI_RGB;
	indexedInfo.header.biClrUsed = 2;
	indexedInfo.colors[1].rgbRed = 255;
	indexedInfo.colors[1].rgbGreen = 255;
	indexedInfo.colors[1].rgbBlue = 255;
	CRaster monoSource;
	passed &= Check(monoSource.CreateCompatible((LPBITMAPINFO)&indexedInfo, 2, 2),
		"create indexed black-and-white source");
	monoSource.GetBMDataPtr()[0] = 0x80;
	monoSource.GetBMDataPtr()[4] = 0x40;
	CRaster monoScaled;
	passed &= Check(monoSource.CreateScaled(&monoScaled, 4, 4, RASTER_INTERPOLATION_NEAREST),
		"nearest-neighbor scales indexed black-and-white input");
	passed &= Check(IsGrayPixel(monoScaled, 0, 0, 0) && IsGrayPixel(monoScaled, 3, 0, 255) &&
		IsGrayPixel(monoScaled, 0, 3, 255) && IsGrayPixel(monoScaled, 3, 3, 0),
		"indexed black-and-white palette is retained");

	passed &= Check(!colorSource.CreateScaled(&spline, 0, 4, RASTER_INTERPOLATION_NEAREST),
		"zero output width is rejected");
	passed &= Check(!colorSource.CreateScaled(&spline, 4, 4, 0), "unknown interpolation mode is rejected");
	passed &= Check(!colorSource.CreateScaled(&colorSource, 4, 4, RASTER_INTERPOLATION_NEAREST),
		"source and destination cannot be the same object");

	if(passed)
		printf("All raster interpolation tests passed\n");
	return passed ? 0 : 1;
}