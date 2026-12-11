#include "stdafx.h"
#include "SaveBMP.h"


PBITMAPINFO CreateBitmapInfoStruct(HBITMAP hBmp)
{ 
    BITMAP bmp; 
    PBITMAPINFO pbmi; 
    WORD    cClrBits; 
 
    // get the bitmap dimensions and color depth
    if (!GetObject(hBmp, sizeof(BITMAP), (LPSTR)&bmp)) 
        return NULL;
	
    // limit the color depth to 24 bits
	if(bmp.bmBitsPixel>24) bmp.bmBitsPixel=24;
    cClrBits = (WORD)(bmp.bmBitsPixel); 
    if (cClrBits == 1) 
        cClrBits = 1; 
    else if (cClrBits <= 4) 
        cClrBits = 4; 
    else if (cClrBits <= 8) 
        cClrBits = 8; 
	else if (cClrBits <= 16) 
        cClrBits = 16; 
    else 
        cClrBits = 24; 
    
    // allocate memory for the bitmap information
	// include a color table for indexed images
	if (cClrBits < 16)  // allocate the color table
		pbmi = (PBITMAPINFO) new BYTE[	sizeof(BITMAPINFOHEADER) +
										sizeof(RGBQUAD) * (1<<cClrBits)];
    else  // allocate only the header
		pbmi = (PBITMAPINFO) new BYTE[ sizeof(BITMAPINFOHEADER)];

  
    // initialize the bitmap information header
    pbmi->bmiHeader.biSize = sizeof(BITMAPINFOHEADER); 
    pbmi->bmiHeader.biWidth = bmp.bmWidth; 
    pbmi->bmiHeader.biHeight = bmp.bmHeight; 
    pbmi->bmiHeader.biPlanes = bmp.bmPlanes; 
    pbmi->bmiHeader.biBitCount = bmp.bmBitsPixel; 
	pbmi->bmiHeader.biXPelsPerMeter = 0;
	pbmi->bmiHeader.biYPelsPerMeter = 0; 

    if (cClrBits < 16) 
        pbmi->bmiHeader.biClrUsed = (1<<cClrBits);
     // use uncompressed bitmap data
	pbmi->bmiHeader.biCompression = BI_RGB; 
 
	// calculate the image size with rows aligned to four bytes
	// see the bytesperline macro in savebmp.h
    pbmi->bmiHeader.biSizeImage =	BYTESPERLINE(pbmi->bmiHeader.biWidth, cClrBits)*
									pbmi->bmiHeader.biHeight; 
 
    // no colors are marked as important
    pbmi->bmiHeader.biClrImportant = 0; 
 
    return pbmi; 
} 


BOOL SaveBitmapToBMPFile(CString &FileName, CBitmap &BMP, CDC &DC) 
 { 
 
	HANDLE hf=NULL;             // file handle
	BITMAPFILEHEADER hdr;       // bitmap file header
	PBITMAPINFOHEADER pbih;     // bitmap information header
	BYTE * pBits=NULL;			// pixel data
	DWORD dwWidthBytes=0;       // bytes per bitmap row
	DWORD dwTmp=0;		    // bytes written

	// create the bitmap information structure
	PBITMAPINFO pbmi=CreateBitmapInfoStruct((HBITMAP)BMP);
 
    pbih = (PBITMAPINFOHEADER) pbmi; 
	
	// allocate memory for the pixel data
	pBits =  new BYTE[pbih->biSizeImage];
    if (!pBits) return FALSE; 

    // read the bitmap pixel data
	if (!GetDIBits(DC.m_hDC, (HBITMAP)BMP, 0, (WORD) pbih->biHeight, 
                   pBits, pbmi, DIB_RGB_COLORS)) 
       return FALSE; 
		
 
    // create the output file
    hf = CreateFile(FileName, 
                   GENERIC_READ | GENERIC_WRITE, 
                   (DWORD) 0, 
                   (LPSECURITY_ATTRIBUTES) NULL, 
                   CREATE_ALWAYS, 
                   FILE_ATTRIBUTE_NORMAL, 
                   (HANDLE) NULL); 
    if (hf == INVALID_HANDLE_VALUE) return FALSE; 
	// set the bmp file signature
    hdr.bfType = 0x4d42;        
 
    // calculate the total file size
    hdr.bfSize = (DWORD) (sizeof(BITMAPFILEHEADER) + 
					pbih->biSize + pbih->biClrUsed 
					* sizeof(RGBQUAD) + pbih->biSizeImage); 
    hdr.bfReserved1 = 0; 
    hdr.bfReserved2 = 0; 
 
    // set the offset to the pixel data
    hdr.bfOffBits = (DWORD) sizeof(BITMAPFILEHEADER) + 
                    pbih->biSize + pbih->biClrUsed 
                    * sizeof (RGBQUAD); 
 
    // write the bitmap file header
    if (!WriteFile(hf, (LPVOID) &hdr, sizeof(BITMAPFILEHEADER), 
       (LPDWORD) &dwTmp, (LPOVERLAPPED) NULL)) 
       return FALSE;
 
    // write the bitmap information header and color table
 
    if (!WriteFile(hf, (LPVOID) pbih, sizeof(BITMAPINFOHEADER) 
                  + pbih->biClrUsed * sizeof (RGBQUAD), 
                  (LPDWORD) &dwTmp, (LPOVERLAPPED) NULL)) 
       return FALSE;
 
	// write the pixel rows
	dwWidthBytes = BYTESPERLINE(pbih->biWidth, pbih->biBitCount);
	LONG i=0, j=0;
	BYTE	*pCurStr=NULL;		// current row pointer
	
	pCurStr=pBits;
	for(i=0; i<pbih->biHeight; i++) // write each row
	{
		if (!WriteFile(hf, (LPSTR) pCurStr, (int) dwWidthBytes, 
                         (LPDWORD) &dwTmp, (LPOVERLAPPED) NULL)) 
			return FALSE;
		pCurStr+=dwWidthBytes;
    }
 
    // close the output file
     if (!CloseHandle(hf)) return FALSE; 
 
    // free the allocated memory
    if(pBits!=NULL) delete[] pBits;
	if(pbmi!=NULL) delete[] pbmi;
	return TRUE;
} 
