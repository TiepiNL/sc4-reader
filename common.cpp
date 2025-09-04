#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "common.h"

BOOL IsVehicule(_entry * pEntry)
{
  return (pEntry->GetGroup() == 0x096E6817 || pEntry->GetGroup() ==  0x096E6739);
}


CUserScreen::CUserScreen(LPCSTR szScreen,HWND hWnd)
{
  m_hWnd     = hWnd;
  m_csScreen = szScreen;
  m_csScreen = "SC-"+m_csScreen;  
  m_iWidth   = -1;
  m_iHeight  = -1;
  m_iX       = -1;
  m_iY       = -1;

  char drive[_MAX_DRIVE];
  char dir[_MAX_DIR];
  char fname[_MAX_FNAME];
  char ext[_MAX_EXT];
  
  CString csPath,csTmp;
  GetModuleFileName(NULL,csPath.GetBuffer(MAX_PATH),MAX_PATH);
	_splitpath(csPath, drive, dir, fname, ext);
  csPath = CString(drive)+CString(dir);

  CString csLeft,csRight,csRect;
  GetPrivateProfileString("READER",m_csScreen,"",csRect.GetBuffer(MAX_PATH),MAX_PATH,csPath+"READER.INI");	
  csRect.ReleaseBuffer();
  int iPos = csRect.Find(",");
  if (iPos != -1)
  {
    csLeft   = csRect.Left(iPos);
    m_iWidth = atoi(csLeft);
    csRect  = csRect.Right(csRect.GetLength()-iPos-1);
    iPos = csRect.Find(",");
    if (iPos != -1)
    {
      csLeft   = csRect.Left(iPos);
      m_iHeight = atoi(csLeft);
      csRect  = csRect.Right(csRect.GetLength()-iPos-1);
      iPos = csRect.Find(",");
      if (iPos != -1)
      {    
        csLeft   = csRect.Left(iPos);
        csRight  = csRect.Right(csRect.GetLength()-iPos-1);
        m_iX= atoi(csLeft);
        m_iY= atoi(csRight);
      }
    }
  }

}

CUserScreen::~CUserScreen()
{
  char drive[_MAX_DRIVE];
  char dir[_MAX_DIR];
  char fname[_MAX_FNAME];
  char ext[_MAX_EXT];
  
  CString csPath,csTmp;
  GetModuleFileName(NULL,csPath.GetBuffer(MAX_PATH),MAX_PATH);
	_splitpath(csPath, drive, dir, fname, ext);
  csPath = CString(drive)+CString(dir);

  CRect rWnd;
  CWnd  *pWnd;
  pWnd = CWnd::FromHandle(m_hWnd);
  if (pWnd && ::IsWindow(pWnd->m_hWnd)) 
  {
    pWnd->GetWindowRect(rWnd);
    csTmp.Format("%d,%d,%d,%d",rWnd.Width(),rWnd.Height(),rWnd.left,rWnd.top);
	  WritePrivateProfileString("READER",m_csScreen,csTmp,csPath+"READER.INI");
  }
}     

void CUserScreen::Resize(BOOL bOnlyMove)
{
    CWnd  *pWnd;
    pWnd = CWnd::FromHandle(m_hWnd);

    if (pWnd && m_iHeight > 0 && m_iWidth > 0)
    {
       int iCxFull=max(GetSystemMetrics(SM_CXFULLSCREEN),GetSystemMetrics(SM_CXVIRTUALSCREEN));
       int iCyFull=max(GetSystemMetrics(SM_CYFULLSCREEN),GetSystemMetrics(SM_CYVIRTUALSCREEN));

       CWnd *pParent = pWnd->GetParent();
       if (pParent)
       {
         CRect rWnd = CRect(CPoint(m_iX,m_iY),CSize(m_iWidth,m_iHeight));
         //pParent->ClientToScreen(rWnd);   
         if (rWnd.top < 0 || rWnd.left < 0) return;
         m_iX = rWnd.left;
         m_iY = rWnd.top;
         m_iWidth = rWnd.Width();
         m_iHeight = rWnd.Height();
       }
       if (bOnlyMove)
       {
         CRect rWnd;
         pWnd->GetWindowRect(rWnd);
         m_iWidth = rWnd.Width();
         m_iHeight = rWnd.Height();
       }
                                             
       if (m_iX < iCxFull && m_iY < iCyFull && (m_iX + m_iWidth > 10) && (m_iY + m_iHeight > 10))
         pWnd->MoveWindow(m_iX,m_iY,m_iWidth,m_iHeight);
       else
       {
         if (m_iWidth <= GetSystemMetrics(SM_CXFULLSCREEN) &&
             m_iHeight <= GetSystemMetrics(SM_CYFULLSCREEN))
            pWnd->MoveWindow(0,0,m_iWidth,m_iHeight);
         else
           pWnd->SetWindowPos(NULL,0,0,0,0,SWP_NOZORDER|SWP_NOSIZE);
       }        
    }
}


CString GetColHeader(int iType)
{
  CString csVal;
  switch (iType)
  {
    case COL_H_ENTRY:     csVal = "Entry"; break;
    case COL_H_COMPRESS:  csVal = "Compressed"; break; 
    case COL_H_FILESIZE:  csVal = "Filesize"; break; 
    case COL_H_LOCATION:  csVal = "Location"; break; 
    case COL_H_NUM:       csVal = "Num"; break; 
    case COL_H_TYPE:      csVal = "Type"; break; 
    case COL_H_GROUP:     csVal = "Group"; break; 
    case COL_H_INSTANCE:  csVal = "Instance"; break;
  }
  return csVal;
}

CString StrToHex(CString szTxt)
{
  char    cVal;
  int     iHi,iLo;
  CString csTxt;  
  for (int iX = 0; iX < strlen(szTxt); iX++)
  {
    cVal = szTxt[iX];
    iLo  = cVal  & 0x0F;
    iHi  = (cVal  & 0xF0)>>4;
    if (iHi < 10)   csTxt += iHi+'0';
    if (iHi >= 10)  csTxt += (iHi-10)+'A';
    if (iLo < 10)   csTxt += iLo+'0';
    if (iLo >= 10)  csTxt += (iLo-10)+'A';
  }
  return csTxt;
}

CString StrToHex(LPCSTR szTxt, int iLength)
{
  char    cVal;
  int     iHi,iLo;
  CString csTxt;  
  for (int iX = 0; iX < iLength; iX++)
  {
    cVal = szTxt[iX];
    iLo  = cVal  & 0x0F;
    iHi  = (cVal  & 0xF0)>>4;
    if (iHi < 10)   csTxt += iHi+'0';
    if (iHi >= 10)  csTxt += (iHi-10)+'A';
    if (iLo < 10)   csTxt += iLo+'0';
    if (iLo >= 10)  csTxt += (iLo-10)+'A';
  }
  return csTxt;
}


CString HexToStr(CString szTxt)
{
  char    cVal;
  int     iHi,iLo;
  szTxt.MakeUpper();
  CString csTxt;  
  for (int iX = 0; iX < strlen(szTxt); iX++)
  {    
    if ((iX % 2) && iX)
    {
       cVal = szTxt[iX-1];
       if (cVal >= '0' && cVal <= '9') iHi = cVal - '0';
       if (cVal >= 'A' && cVal <= 'F') iHi = cVal - 'A'+ 10;
       iHi = iHi << 4;
       cVal = szTxt[iX];
       if (cVal >= '0' && cVal <= '9') iLo = cVal - '0';
       if (cVal >= 'A' && cVal <= 'F') iLo = cVal - 'A' + 10;
       cVal = iHi+iLo;
       csTxt += cVal;
    }

  }
  return  csTxt;
}


CString HexToStr(LPCSTR szTxt, int iLength)
{
  char    cVal;
  int     iHi,iLo;  
  CString csTxt;  
  for (int iX = 0; iX < iLength; iX++)
  {    
    if ((iX % 2) && iX)
    {
       cVal = szTxt[iX-1];
       if (cVal >= '0' && cVal <= '9') iHi = cVal - '0';
       if (cVal >= 'A' && cVal <= 'F') iHi = cVal - 'A'+ 10;
       iHi = iHi << 4;
       cVal = szTxt[iX];
       if (cVal >= '0' && cVal <= '9') iLo = cVal - '0';
       if (cVal >= 'A' && cVal <= 'F') iLo = cVal - 'A' + 10;
       cVal = iHi+iLo;
       csTxt += cVal;
    }

  }
  return  csTxt;
}



CString GetItemInfo(_entry	*pData, long lCol)
{
  CString csPreview;
  switch(lCol)
  {
     case COL_H_ENTRY:
       csPreview = GetPreview(pData->flag); break;
     case COL_H_COMPRESS:
       if (pData->compressed == -1)
           csPreview = "?";
       else
       	  csPreview = (pData->compressed==1)?"Y":"N";
       break;
     case COL_H_FILESIZE:
       csPreview.Format("%d",pData->filesize); break;
     case COL_H_LOCATION:
       csPreview.Format("%d",pData->filelocation); break;
     case COL_H_NUM:
       csPreview.Format("%d",pData->order); break;
     case COL_H_TYPE:
       csPreview.Format("%08x",*(DWORD*)(pData->buffer+0)); break;
     case COL_H_GROUP:
       csPreview.Format("%08x",*(DWORD*)(pData->buffer+4)); break;
     case COL_H_INSTANCE:
        csPreview.Format("%08x",*(DWORD*)(pData->buffer+8)); break;   
  }

  return csPreview;
}


#define  RANGE    255
#define  HLSMAX   RANGE /* H,L, and S vary over 0-HLSMAX */ 
#define  RGBMAX   255   /* R,G, and B vary over 0-RGBMAX */ 
                           /* HLSMAX BEST IF DIVISIBLE BY 6 */ 
                           /* RGBMAX, HLSMAX must each fit in a byte. */ 

   /* Hue is undefined if Saturation is 0 (grey-scale) */ 
   /* This value determines where the Hue scrollbar is */ 
   /* initially set for achromatic colors */ 
#define UNDEFINED (HLSMAX*2/3)

void  RGBtoHLS(DWORD lRGBColor,WORD &H,WORD&L,WORD &S)
{
   WORD R,G,B;          /* input RGB values */ 
   BYTE cMax,cMin;      /* max and min RGB values */ 
   WORD  Rdelta,Gdelta,Bdelta; /* intermediate value: % of spread from max   */ 
   /* get R, G, and B out of DWORD */ 
   R = GetRValue(lRGBColor);
   G = GetGValue(lRGBColor);
   B = GetBValue(lRGBColor);

   /* calculate lightness */ 
   cMax = max( max(R,G), B);
   cMin = min( min(R,G), B);
   L = ( ((cMax+cMin)*HLSMAX) + RGBMAX )/(2*RGBMAX);

   if (cMax == cMin) {           /* r=g=b --> achromatic case */ 
         S = 0;                     /* saturation */ 
         H = UNDEFINED;             /* hue */ 
      }
      else {                        /* chromatic case */ 
         /* saturation */ 
         if (L <= (HLSMAX/2))
            S = ( ((cMax-cMin)*HLSMAX) + ((cMax+cMin)/2) ) / (cMax+cMin);
         else
            S = ( ((cMax-cMin)*HLSMAX) + ((2*RGBMAX-cMax-cMin)/2) )
               / (2*RGBMAX-cMax-cMin);

         /* hue */ 
      Rdelta = ( ((cMax-R)*(HLSMAX/6)) + ((cMax-cMin)/2) ) / (cMax-cMin);
      Gdelta = ( ((cMax-G)*(HLSMAX/6)) + ((cMax-cMin)/2) ) / (cMax-cMin);
      Bdelta = ( ((cMax-B)*(HLSMAX/6)) + ((cMax-cMin)/2) ) / (cMax-cMin);

         if (R == cMax)
            H = Bdelta - Gdelta;
         else if (G == cMax)
            H = (HLSMAX/3) + Rdelta - Bdelta;
         else /* B == cMax */ 
            H = ((2*HLSMAX)/3) + Gdelta - Rdelta;

         if (H < 0)
            H += HLSMAX;
         if (H > HLSMAX)
            H -= HLSMAX;
      }      
   }

   /* utility routine for HLStoRGB */ 
   WORD HueToRGB(WORD n1,WORD n2,WORD hue)
   {
      /* range check: note values passed add/subtract thirds of range */ 
      if (hue < 0)
         hue += HLSMAX;
 
      if (hue > HLSMAX)
         hue -= HLSMAX;

      /* return r,g, or b value from this tridrant */ 
      if (hue < (HLSMAX/6))
          return ( n1 + (((n2-n1)*hue+(HLSMAX/12))/(HLSMAX/6)) );
      if (hue < (HLSMAX/2))
         return ( n2 );
      if (hue < ((HLSMAX*2)/3))
         return ( n1 +    (((n2-n1)*(((HLSMAX*2)/3)-hue)+(HLSMAX/12))/(HLSMAX/6))
   );
      else
         return ( n1 );
   }

   DWORD HLStoRGB(WORD hue, WORD lum,WORD sat)
    {
      WORD R,G,B;                /* RGB component values */ 
      WORD  Magic1,Magic2;       /* calculated magic numbers (really!) */ 

      if (sat == 0) {            /* achromatic case */ 
         R=G=B=(lum*RGBMAX)/HLSMAX;
         if (hue != UNDEFINED) {
            /* ERROR */ 
          }
       }
      else  {                    /* chromatic case */ 
         /* set up magic numbers */ 
         if (lum <= (HLSMAX/2))
            Magic2 = (lum*(HLSMAX + sat) + (HLSMAX/2))/HLSMAX;
         else
            Magic2 = lum + sat - ((lum*sat) + (HLSMAX/2))/HLSMAX;
         Magic1 = 2*lum-Magic2;

         /* get RGB, change units from HLSMAX to RGBMAX */ 
         R = (HueToRGB(Magic1,Magic2,hue+(HLSMAX/3))*RGBMAX + (HLSMAX/2))/HLSMAX;
         G = (HueToRGB(Magic1,Magic2,hue)*RGBMAX + (HLSMAX/2)) / HLSMAX;
         B = (HueToRGB(Magic1,Magic2,hue-(HLSMAX/3))*RGBMAX +  (HLSMAX/2))/HLSMAX;
      }
      return(RGB(R,G,B));
    }
