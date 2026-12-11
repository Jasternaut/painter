
// calculate the number of bytes in a dib row, aligned to a dword
// width is the row width in pixels; bpp is the number of bits per pixel
#define BYTESPERLINE(Width, BPP) ((WORD)((((DWORD)(Width) * (DWORD)(BPP) + 31) >> 5)) << 2) 

BOOL SaveBitmapToBMPFile(CString &FileName, CBitmap &BMP, CDC &DC);
PBITMAPINFO CreateBitmapInfoStruct(HBITMAP hBmp);
