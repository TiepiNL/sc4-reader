// Tab3DMMat.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "ximage.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgProgress.h"
#include "fshtool.h"
#include "s3d_ext.h"
#include "Tab3DMMat.h"
#include "DlgChangeInstance.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTab3DMMat dialog


CTab3DMMat::CTab3DMMat(long *pS3D, CWnd* pParent,CReaderDoc*pDoc,_entry * pEntry)
	: CTabPageSSL(CTab3DMMat::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTab3DMMat)
	//}}AFX_DATA_INIT
	m_pCxImage = NULL;
	m_pDoc     = pDoc;
  m_pS3D     = pS3D;
  m_pEntry   = pEntry;   
}

CTab3DMMat::~CTab3DMMat()
{
	if (m_pCxImage) delete (CxImage*)m_pCxImage; 
}


void CTab3DMMat::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTab3DMMat)	
	DDX_Control(pDX, ST_frame, m_ST_frame);  
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTab3DMMat, CTabPageSSL)
	//{{AFX_MSG_MAP(CTab3DMMat)
	ON_WM_SIZE()	
	ON_WM_PAINT()		
  ON_MESSAGE(WM_USER_DISPLAY,OnSelchangeFsh)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTab3DMMat message handlers

BOOL CTab3DMMat::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();  
  
  m_pdlgScroll=new CDlg3DMMat(m_pS3D,this,m_pDoc,m_pEntry);
	CRect rc;
	GetDlgItem(ST_placeholder)->GetWindowRect(rc);
	ScreenToClient(&rc);
	m_pdlgScroll->MoveWindow(rc);


  CDC *pDC = GetDC();
  m_dcMem.CreateCompatibleDC(pDC);
  ReleaseDC(pDC);
   
  
  _s3d_block  Block;
  long lCount = GetBlocksCount(*m_pS3D,4);
  for (int iX = 0; iX < lCount; iX++)
  {
     GetBlocksT(*m_pS3D,iX,&Block,4);
     m_aBlock.AddTail(Block);
  }  
  m_hBmp     = NULL;


  return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CTab3DMMat::OnActivatePage (int nIndex) 
{  
  _s3d_block  Block;
  m_aBlock.RemoveAll();
  long lCount = GetBlocksCount(*m_pS3D,4);
  for (int iX = 0; iX < lCount; iX++)
  {
     GetBlocksT(*m_pS3D,iX,&Block,4);
     m_aBlock.AddTail(Block);
  }  
  m_hBmp     = NULL;  

}


void CTab3DMMat::OnSize(UINT nType, int cx, int cy) 
{
	CTabPageSSL::OnSize(nType, cx, cy);
	
	if (m_ST_frame.m_hWnd)
	{		
    m_ST_frame.SetWindowPos(NULL,0,0,cx-220,cy,SWP_NOMOVE|SWP_NOZORDER);	         
    m_ST_frame.Invalidate();
        
    m_pdlgScroll->SetWindowPos(NULL,0,0,310,cy,SWP_NOMOVE|SWP_NOZORDER);	         
    m_pdlgScroll->Invalidate();
	}	
}

void CTab3DMMat::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
  Paint(&dc);
}

void CTab3DMMat::Paint(CDC *pDC) 
{			
	if (m_pCxImage)	 // Display PNG , JPG & BMP file
	{	
		
		CRect rWnd;
		m_ST_frame.GetWindowRect(rWnd);	
		ScreenToClient(rWnd);
		pDC->BitBlt(rWnd.left,rWnd.top,rWnd.Width(),rWnd.Height(), &m_dcMem, 0, 0,SRCCOPY);           
	}	
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

LRESULT CTab3DMMat::OnSelchangeFsh(WPARAM wParam,LPARAM lParam) 
{
 
  CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return 0;  

  if (wParam)
  {        
    if (m_pCxImage) delete ((CxImage*)m_pCxImage);
	  m_pCxImage = NULL;
    
    _s3d_material_elem *pTexture=NULL;
       

    CString csTmp;
   	_entry		 *pEntry;		
   	pEntry = m_pDoc->SearchFastInstance(m_pdlgScroll->m_iID,ENT_FSH,GRP_FSH);
    if (!pEntry)
      pEntry = m_pDoc->SearchFastInstance(m_pdlgScroll->m_iID,ENT_FSH,NULL);
   	if (pEntry)
   	{
   		ULONG iSize;
   		unsigned char * pBuffer;
      pEntry->GetFile((char**)&pBuffer,&iSize);
    
   				
   		CMemRFile Output;
   		if (FSHtoBMP(pBuffer,iSize,&Output))
   		{
   			int iSize = Output.GetLength();					
   		
   			char * pBufferOut = new char[iSize];
   			Output.Seek(0,CFile::begin);
   			Output.Read(pBufferOut,iSize);		
   		
   			m_pCxImage = new CxImage((BYTE *)pBufferOut,(DWORD)iSize,CXIMAGE_FORMAT_BMP);    			
   			delete []pBufferOut;
   
        CDC *pDC = GetDC();
        m_hBmp = ((CxImage*)m_pCxImage)->MakeBitmap(pDC->m_hDC);
        ReleaseDC(pDC);
    	  SelectObject(m_dcMem, m_hBmp);
   		}			   		
   	}	
    Invalidate();
  }
  return 1;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////



