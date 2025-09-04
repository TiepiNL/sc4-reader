// FormXim.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "FormXim.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormXim

IMPLEMENT_DYNCREATE(CFormXim, CFormView)

CFormXim::CFormXim()
	: CFormView(CFormXim::IDD)
{
	//{{AFX_DATA_INIT(CFormXim)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CFormXim::~CFormXim()
{
}

void CFormXim::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormXim)
	DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormXim, CFormView)
	//{{AFX_MSG_MAP(CFormXim)
	ON_WM_SIZE()	
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormXim message handlers

void CFormXim::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
	OnSize(0,m_iCX,m_iCY);
}

void CFormXim::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;
	
	if (m_Grid.m_hWnd)
		m_Grid.SetWindowPos(NULL,10,50,cx-20,cy-60,SWP_NOZORDER);		
}

/////////////////////////////////////////////////////////////////////////////
void  CFormXim::SetData(_entry *pData)
{
	m_pEntry = pData;

	char *pBuffer;
	ULONG  iSize;
	
	if (!pData) return;	
	
  pData->GetRawFile(&pBuffer,&iSize);
	
	m_Data.value.RemoveAll();
	m_Data.DecodeHLS(pBuffer,iSize);  
	Display();
}

/////////////////////////////////////////////////////////////////////////////
void CFormXim::Display() 
{
	CString csTmp;

	m_Grid.DeleteAllItems();  
	m_Grid.SetColumnCount(2);
	m_Grid.SetRowCount(m_Data.value.GetSize()+1);
	
	m_Grid.SetItemText(0,1,"Values");
	m_Grid.SetItemBkColour(0,0,RGB(31,102,182));
	m_Grid.SetItemBkColour(0,1,RGB(31,102,182));
	for (int iX = 0; iX < m_Data.value.GetSize(); iX++)
	{
	  csTmp.Format("0x%08X",m_Data.value.GetAt(iX));
	  m_Grid.SetItemText(iX+1,1,csTmp);
	  csTmp.Format("Field %d",iX);
	  m_Grid.SetItemText(iX+1,0,csTmp);
	}	
}
