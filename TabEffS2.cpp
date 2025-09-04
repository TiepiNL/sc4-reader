// TabEffS2.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "ximage.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "TabEffS2.h"
#include "fshtool.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTabEffS2 dialog


CTabEffS2::CTabEffS2(CReaderDoc *pDoc,_effdir_s2 *pData,CWnd* pParent /*=NULL*/)
	: CTabPageSSL(CTabEffS2::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTabEffS2)
	m_ED_affect_speed = 0.0f;
	m_ED_intensity_var = 0.0f;
	m_ED_inverse_flag = 0;
	m_ED_repeat_flag = 0;
	m_ED_size_var = 0.0f;
	//}}AFX_DATA_INIT
  m_pData    = pData;
  m_pCxImage = NULL;
  m_pDoc     = pDoc;

}

CTabEffS2::~CTabEffS2()
{
  if (m_pCxImage) delete (CxImage*)m_pCxImage; 
  m_pCxImage = NULL;
}



void CTabEffS2::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTabEffS2)
	DDX_Control(pDX, ST_frame, m_ST_frame);
	DDX_Control(pDX, ED_resource_key, m_ED_resource_key);
	DDX_Control(pDX, LB_y_axis, m_LB_y_axis);
	DDX_Control(pDX, LB_size, m_LB_size);
	DDX_Control(pDX, LB_rotation, m_LB_rotation);
	DDX_Control(pDX, LB_color, m_LB_color);
	DDX_Control(pDX, LB_alpha, m_LB_alpha);
	DDX_Text(pDX, ED_effect_speed, m_ED_affect_speed);
	DDX_Text(pDX, ED_intensity_var, m_ED_intensity_var);
	DDX_Text(pDX, ED_inverse_flag, m_ED_inverse_flag);
	DDX_Text(pDX, ED_repeat_flag, m_ED_repeat_flag);
	DDX_Text(pDX, ED_size_var, m_ED_size_var);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTabEffS2, CTabPageSSL)
	//{{AFX_MSG_MAP(CTabEffS2)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTabEffS2 message handlers

BOOL CTabEffS2::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();
	
  float   fValue;
  CString csTmp;
  long    lFormat;
  _effdir_color_adj *pColor;

  lFormat = MakeFloatFormat(0,0,1,0,5);

  csTmp.Format("0x%08x",m_pData->resource_key);
	m_ED_resource_key.SetWindowText(csTmp);

  m_ED_inverse_flag = m_pData->inverse_flg;
  m_ED_repeat_flag  = m_pData->repeat_flg;
  m_ED_affect_speed = m_pData->speed;
  m_ED_intensity_var = m_pData->initial_intensity_var;
  m_ED_size_var      = m_pData->initial_size_var;

  POSITION pos;
  m_LB_rotation.ResetContent();
  for (pos = m_pData->rotation_over_time_list.GetHeadPosition(); pos;)
  {
    fValue = m_pData->rotation_over_time_list.GetNext(pos);
    csTmp  = ConvertFloatToString(fValue,lFormat);
    m_LB_rotation.AddString(csTmp);
  }

  m_LB_size.ResetContent();
  for (pos = m_pData->size_adj_over_time_list.GetHeadPosition(); pos;)
  {
    fValue = m_pData->size_adj_over_time_list.GetNext(pos);
    csTmp  = ConvertFloatToString(fValue,lFormat);
    m_LB_size.AddString(csTmp);
  }

  m_LB_alpha.ResetContent();
  for (pos = m_pData->alpha_adj_over_time_list.GetHeadPosition(); pos;)
  {
    fValue = m_pData->alpha_adj_over_time_list.GetNext(pos);
    csTmp  = ConvertFloatToString(fValue,lFormat);
    m_LB_alpha.AddString(csTmp);
  }

   m_LB_color.ResetContent();
  for (pos = m_pData->color_adj_over_time_list.GetHeadPosition(); pos;)
  {
    pColor = &m_pData->color_adj_over_time_list.GetNext(pos);
    csTmp.Format("%s,%s,%s",ConvertFloatToString(pColor->red,lFormat),ConvertFloatToString(pColor->green,lFormat),ConvertFloatToString(pColor->blue,lFormat));
    m_LB_color.AddString(csTmp);
  }

   m_LB_y_axis.ResetContent();
  for (pos = m_pData->y_axis_adj_over_time_list.GetHeadPosition(); pos;)
  {
    fValue = m_pData->y_axis_adj_over_time_list.GetNext(pos);
    csTmp  = ConvertFloatToString(fValue,lFormat);
    m_LB_y_axis.AddString(csTmp);
  }

  _entry * pEntry = m_pDoc->SearchFastInstance(m_pData->resource_key,ENT_FSH,NULL);    
  if (pEntry)
  {
    ULONG iSize;
	  unsigned char * pBuffer;  
    pEntry->GetFile((char**)&pBuffer,&iSize);  

    if (m_pCxImage) delete (CxImage*)m_pCxImage; 
    m_pCxImage = NULL;

    if (pEntry->flag == FLG_PNG)
    {      
			m_pCxImage = new CxImage((BYTE *)pBuffer,(DWORD)iSize,CXIMAGE_FORMAT_PNG);    						
    }
		else if (pEntry->flag == FLG_JFIF)
    {
			m_pCxImage = new CxImage((BYTE*)pBuffer,(DWORD)iSize,CXIMAGE_FORMAT_JPG);    		
    }
		else if (pEntry->flag == FLG_BMP)
		{			
			m_pCxImage = new CxImage((BYTE *)pBuffer,(DWORD)iSize,CXIMAGE_FORMAT_BMP);    					
		}
		else if (pEntry->flag == FLG_FSH)
		{					
      CListFsh  FshList;
      FshList.RemoveAll();
			if (FSHtoBMP(pBuffer,iSize,FshList) && FshList.GetCount())
			{
        CString  csTmp;
        char * pBufferOut = NULL, *pAlphaOut = NULL;     
        
        _fsh_bmp *pFsh= (_fsh_bmp *)&FshList.GetTail();
        int iSize      = pFsh->Bmp.GetLength();
        int iAlphaSize = pFsh->Alpha.GetLength();
        if (iSize) 
        {
           pBufferOut = new char[iSize];
           pFsh->Bmp.Seek(0,CFile::begin);
			     pFsh->Bmp.Read(pBufferOut,iSize);
           if (iAlphaSize)
           {
             pAlphaOut = new char[iAlphaSize];
             pFsh->Alpha.Seek(0,CFile::begin);
			       pFsh->Alpha.Read(pAlphaOut,iAlphaSize);		  
           }
           m_pCxImage = new CxImage((BYTE *)pBufferOut,(DWORD)iSize,CXIMAGE_FORMAT_BMP);    			             
           CxImage* pAlphaImg = new CxImage((BYTE *)pAlphaOut,(DWORD)iAlphaSize,CXIMAGE_FORMAT_BMP);    			
           pAlphaImg->GrayScale();
           ((CxImage*)m_pCxImage)->AlphaSet(*pAlphaImg);
           delete pAlphaImg;
           pAlphaImg = NULL;
           if (pBufferOut) delete []pBufferOut;
           if (pAlphaOut)  delete []pAlphaOut;       
        }   
      }
    }	
  }

  UpdateData(FALSE);
  Invalidate();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CTabEffS2::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
  if (m_pCxImage)	 // Display PNG , JPG & BMP file
  {		      
    CRect rWnd,rClip;
	  m_ST_frame.GetWindowRect(rWnd);	    
    ScreenToClient(rWnd);    
    rClip = rWnd;        
    ((CxImage*)m_pCxImage)->Draw(dc.m_hDC,rWnd.left,rWnd.top,-1,-1,&rClip);    
  }		

}
