// filter.cpp: implementation of cfilter and its derived classes
// copyright alexey polyakov 2002
////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Filter.h"
#include "Raster.h"
#include <math.h>


BOOL CDotFilter::TransformPix(LONG x, LONG y)
{
	BYTE *pDPix=NULL, *pSPix=NULL;
	// check the source bitmap
	if(	m_pSourceBM==NULL )
		return FALSE;
	// use the source bitmap as the destination when none is set
	if(	m_pDestBM==NULL)
		m_pDestBM=m_pSourceBM;
	// get the source and destination pixels
	if(	(pDPix=m_pDestBM->GetPixPtr(x, y))==NULL ||
		(pSPix=m_pSourceBM->GetPixPtr(x, y))==NULL)
		return FALSE;
	// transform the blue, green, and red channels
	*pDPix=BGRTransTable[0][*pSPix];
	*(pDPix+1)=BGRTransTable[1][*(pSPix+1)];
	*(pDPix+2)=BGRTransTable[2][*(pSPix+2)];
	return TRUE;
};

BOOL CHistogram::Init(int offset_b, int offset_t)
{
	int range=0;
	// set values below the lower threshold to zero
	for(int i=0, t=0; t<3; t++)
		for(i=0; i<offset_b; i++)
		{
			BGRTransTable[t][i]=0;
		}
	// set values above the upper threshold to 255
	for(int t=0; t<3; t++)
		for(int i=255; i>=256-offset_t; i--)
		{
			BGRTransTable[t][i]=255;
		}
	// scale values between the thresholds to the full range
	double step=256./(256-(offset_b+offset_t));
	for(int t=0; t<3; t++)
	{
		double value=0.;
		for(int i=offset_b; i<256-offset_t; i++)
		{
			BGRTransTable[t][i]=(int)((value)+0.5);
			value+=step;
		}
	}
	return TRUE;
};

// median brightness used for contrast adjustment
#define CONTRAST_MEDIAN 159
BOOL CBrightCont::Init(int b_offset, int c_offset)
{
	int i=0,	// pixel value
		t=0,	// channel index
		t_index=0, // upper threshold index
		b_index=0, // lower threshold index
		value_offset; // adjustment amount
	double value=0.; // mapped value
	// apply the brightness offset
	for(i, t=0; t<3; t++)
		for(i=0; i<256; i++)
		{
			if( i+b_offset>255) BGRTransTable[t][i]=255;
			else if( i+b_offset<0) BGRTransTable[t][i]=0;
			else BGRTransTable[t][i]=i+b_offset;
		}
	// adjust contrast
	if(c_offset<0)// reduce contrast
	{
		for(i=0, t=0; t<3; t++)
		for(i=0; i<256; i++)
		if(BGRTransTable[t][i]<CONTRAST_MEDIAN)
		{
			// move dark values toward the median
			value_offset=(CONTRAST_MEDIAN-BGRTransTable[t][i])*c_offset/128;
			if(BGRTransTable[t][i]-value_offset>CONTRAST_MEDIAN) BGRTransTable[t][i]=CONTRAST_MEDIAN;
				else BGRTransTable[t][i]-=value_offset;
		}
		else
		{
			// move bright values toward the median
			value_offset=(BGRTransTable[t][i]-CONTRAST_MEDIAN)*c_offset/128;
			if(BGRTransTable[t][i]+value_offset<CONTRAST_MEDIAN) BGRTransTable[t][i]=CONTRAST_MEDIAN;
				else BGRTransTable[t][i]+=value_offset;
		}
	}
	else	if(c_offset>0)
	// increase contrast
	{
		// calculate the lower threshold offset
		int offset_b=c_offset*CONTRAST_MEDIAN/128;
		// set values below the lower threshold to zero
		for(t=0; t<3; t++)
		for(b_index=0; b_index<256; b_index++)
		{
			if(BGRTransTable[t][b_index]<offset_b)
				BGRTransTable[t][b_index]=0;
			else break;
		}
		// calculate the upper threshold offset
		int offset_t=c_offset*128/CONTRAST_MEDIAN;
		// set values above the upper threshold to 255
		for(t=0; t<3; t++)
		for(t_index=255; t_index>=0; t_index--)
		{
			if(	BGRTransTable[t][t_index]+offset_t>255)
				BGRTransTable[t][t_index]=255;
			else break;
		}
		// calculate the scale between the thresholds
		double step=256./(256-(offset_b+offset_t));
		// map the remaining values to the full range
		for(t=0; t<3; t++)
		{
			value=0.;
			for(i=b_index; i<=t_index; i++)
			{
				if(BGRTransTable[t][i]>=offset_b || BGRTransTable[t][i]<256-offset_t)
				{
					value=(int)((BGRTransTable[t][i]-offset_b)*step+0.5);	
					if(value>255) value=255;
					BGRTransTable[t][i]=(int)(value);
				}
			}
		}
	}

	return TRUE;
};

CInvertColors::CInvertColors()
{
	for(int i=0, t=0; t<3; t++)
		for(i=0; i<256; i++)
		{
			BGRTransTable[t][i]=255-i;
		}
};
#define STONE_OFFSET_X 3
#define STONE_OFFSET_Y -3
BOOL CEmboss::TransformPix(LONG x, LONG y)
{
	BYTE *pDPix=NULL, *pSPix1=NULL, *pSPix2=NULL;
	// check the source and destination bitmaps
	if(	m_pSourceBM==NULL || m_pDestBM==NULL )
		return FALSE;
	
	// get the source and destination pixels
	if(	(pDPix=m_pDestBM->GetPixPtr(x, y))==NULL || 
		(pSPix1=m_pSourceBM->GetPixPtr(x, y))==NULL)  return FALSE;

	if(	(pSPix2=m_pSourceBM->GetPixPtr(x+STONE_OFFSET_X, y+STONE_OFFSET_Y))==NULL)
		pSPix2=pSPix1;
	// calculate the brightness values
	BYTE Y1, Y2;
	Y1=(BYTE)(0.11*(*pSPix1) + 0.59*(*(pSPix1+1)) + 0.3*(*(pSPix1+2)));
	Y2=(BYTE)(0.11*(*pSPix2) + 0.59*(*(pSPix2+1)) + 0.3*(*(pSPix2+2)));
	// create a gray value from the brightness difference
	BYTE d=(Y1-Y2+255)/2;

	// write the gray value to each channel
	*pDPix=d;
	*(pDPix+1)=d;
	*(pDPix+2)=d;
	return TRUE;
};

// matrix filter implementation

BOOL CMatrixFilter::TransformPix(LONG x, LONG y)
{
	BYTE *pDPix=NULL, *pSPix=NULL;
	// check the source and destination bitmaps
	if(	m_pSourceBM==NULL || m_pDestBM==NULL)
		return FALSE;

	// limit the filter window to the image bounds
	int x_start=0;
	int dx=m_rangX/2, dy=m_rangY/2;

	if(x-dx<0) x_start=dx-x;

	int y_start=0;
	if(y-dy<0) y_start=dy-y;

	int x_finish=m_rangX;
	if(x+dx>m_pSourceBM->GetBMWidth()) 
		x_finish-=(x+dx-m_pSourceBM->GetBMWidth());

	int y_finish=m_rangY;
	if(y+dy>m_pSourceBM->GetBMHeight() ) 
		y_finish-=(y+dy-m_pSourceBM->GetBMHeight());
	
	// apply the matrix to each color channel
	int NewBGR[3];
	int count=0;
	for(int c=0, mx=0, my=0; c<3; c++)
	{
		NewBGR[c]=0; count=0;
		for(my=y_start; my<y_finish; my++)
		for(mx=x_start; mx<x_finish; mx++)
		{
			if((pSPix=m_pSourceBM->GetPixPtr(x+(mx-dx),
											 y+(my-dy)))!=NULL)
			 {
				NewBGR[c]+=(m_pMatrix[my*m_rangX+mx]*(*(pSPix+c)));
				count+=m_pMatrix[my*m_rangX+mx];
			 }
				
		}
	}
	// get the destination pixel
	pDPix=m_pDestBM->GetPixPtr(x, y);
	
	// normalize and clamp each channel
	for(int c=0; c<3; c++)
	{
		// divide by the sum of matrix weights
		if(count!=0)
			NewBGR[c]=NewBGR[c]/count;
		if(NewBGR[c]<0)
			NewBGR[c]=0;
		else if(NewBGR[c]>255)
			NewBGR[c]=255;
			
		*(pDPix+c)=NewBGR[c];
	}
	
	return TRUE;
};


const int BlurMatrix[25]=
	{	1,	1,	1, 1,	1,
		1,	1,	1, 1,	1,
		1,	1,	1, 1,	1,
		1,	1,	1, 1,	1,
		1,	1,	1, 1,	1
	};

// contour filter matrix
#define CONTOUR_COEFF 3
const int ConturMatrix[9]=
	{	-1*CONTOUR_COEFF,	-1*CONTOUR_COEFF,	-1*CONTOUR_COEFF,
		-1*CONTOUR_COEFF,	8*CONTOUR_COEFF,	-1*CONTOUR_COEFF,
		-1*CONTOUR_COEFF,	-1*CONTOUR_COEFF,	-1*CONTOUR_COEFF
	};


CBlur::CBlur()
{
	m_pMatrix=BlurMatrix;
	m_rangX=5;
	m_rangY=5;
};

CContour::CContour()
{
	m_pMatrix=ConturMatrix;
	m_rangX=3;
	m_rangY=3;
}


CSharp::CSharp()
{
	m_pMatrix=BlurMatrix;
	m_rangX=5;
	m_rangY=5;
};
// sharpening strength
#define SHARP_COEFF 3
BOOL CSharp::TransformPix(LONG x, LONG y)
{
	// blur the source pixel first
	if(!CMatrixFilter::TransformPix(x, y))
		return FALSE;
	BYTE *pDPix=NULL, *pSPix=NULL;
	
	pSPix=m_pSourceBM->GetPixPtr(x,y);
	pDPix=m_pDestBM->GetPixPtr(x, y);
	int d=0;
	for(int c=0; c<3; c++)
	{
		// calculate the channel difference
		d=*(pSPix+c)-*(pDPix+c);
		// increase the difference
		d*=SHARP_COEFF;
		// clamp the sharpened channel value
		if(*(pDPix+c)+d <0)	
			*(pDPix+c)=0;
		else
			if(*(pDPix+c)+d > 255)
				*(pDPix+c)=255;
		else 
				*(pDPix+c)+=d;
		
	}
	return TRUE;
}
// calculate pixel brightness
BYTE Y(PBYTE pPix);

CDeNoise::CDeNoise()
{
	m_pMatrix=NULL;
	m_rangX=5;
	m_rangY=5;

	m_dK=2.0;
	m_nWhatToDo=0;
};

BOOL CDeNoise::TransformPix(LONG x, LONG y)
{

	BYTE *pDPix=NULL, *pSPix=NULL;
	// check the source and destination bitmaps
	if(	m_pSourceBM==NULL || m_pDestBM==NULL)
		return FALSE;

	// limit the filter window to the image bounds
	int x_start=0;
	int dx=m_rangX/2, dy=m_rangY/2;
	
	if(x-dx<0) x_start=dx-x;

	int y_start=0;
	if(y-dy<0) y_start=dy-y;

	int x_finish=m_rangX;
	if(x+dx>m_pSourceBM->GetBMWidth()) 
		x_finish-=(x+dx-m_pSourceBM->GetBMWidth());

	int y_finish=m_rangY;
	if(y+dy>m_pSourceBM->GetBMHeight() ) 
		y_finish-=(y+dy-m_pSourceBM->GetBMHeight());
	
	// calculate the average brightness in the window
	int mx=0, my=0; 
	int avgY=0, count=0;

	for(my=y_start; my<y_finish; my++)
		for(mx=x_start; mx<x_finish; mx++)
		{
			if((pSPix=m_pSourceBM->GetPixPtr(x+(mx-dx),
											 y+(my-dy)))!=NULL)
			{
				avgY+=Y(pSPix);
				count++;
			}
		}

	// calculate the total brightness deviation
	int sumVar=0;
	for(my=y_start; my<y_finish; my++)
		for(mx=x_start; mx<x_finish; mx++)
		{
			if((pSPix=m_pSourceBM->GetPixPtr(x+(mx-dx),
											 y+(my-dy)))!=NULL)
			{
				sumVar+=abs(avgY-count*Y(pSPix));
			}
		}

	// get the source pixel and its deviation ratio
	pSPix=m_pSourceBM->GetPixPtr(x, y);
	double Pi= sumVar>0?abs(avgY-count*Y(pSPix))/sumVar:0;
	
	// get the destination pixel
	pDPix=m_pDestBM->GetPixPtr(x, y);
	BYTE NewValue=255;
	
	int NewBGR[3], count2=0; 

	switch(m_nWhatToDo)
	{
	case 0: // smooth noise
			if(Pi> m_dK/count) // noisy pixel
			{
				NewBGR[0]=NewBGR[1]=NewBGR[2]=0;
				count2=0;
				
				// average nearby pixels with similar brightness
				for(my=y_start; my<y_finish; my++)
					for(mx=x_start; mx<x_finish; mx++)
					{
						if((pSPix=m_pSourceBM->GetPixPtr(x+(mx-dx),	y+(my-dy)))!=NULL &&
						  ((sumVar>0?abs(avgY-count*Y(pSPix))/sumVar:0)<= m_dK/count))
						{
							for(int c=0; c<3; c++)	NewBGR[c]+=*(pSPix+c);
							count2++;
						}
					}
				// write the average to the destination pixel
				for(int c=0; c<3; c++)	*(pDPix+c)=NewBGR[c]/count2;
			}
			else // not a noisy pixel
				// copy the source pixel unchanged
				for(int c=0; c<3; c++)	*(pDPix+c)=*(pSPix+c);
	break;
	case 1:   // show noise
		if(Pi> m_dK*1.0/count) // noise pixel - select
				NewValue=128;
		for(int c=0; c<3; c++)	*(pDPix+c)=NewValue;
	break;
	}
		
	return TRUE;
}

// calculate pixel brightness
BYTE Y(PBYTE pPix)
{
	return( (BYTE)(0.11*(*pPix) + 0.59*(*(pPix+1)) + 0.3*(*(pPix+2))) );
}