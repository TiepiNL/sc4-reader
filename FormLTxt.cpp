// FormLTxt.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgProgress.h"
#include "FormLTxt.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormLTxt

IMPLEMENT_DYNCREATE(CFormLTxt, CFormView)

CFormLTxt::CFormLTxt()
	: CFormView(CFormLTxt::IDD)
{
	//{{AFX_DATA_INIT(CFormLTxt)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CFormLTxt::~CFormLTxt()
{
}

void CFormLTxt::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormLTxt)
	DDX_Control(pDX, ED_decode, m_ED_decode);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormLTxt, CFormView)
	//{{AFX_MSG_MAP(CFormLTxt)
	ON_WM_SIZE()
	ON_BN_CLICKED(PB_apply, OnApply)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormLTxt message handlers
void CFormLTxt::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
	OnSize(0,m_iCX,m_iCY);
	
}


void CFormLTxt::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);	
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;
	
	if (m_ED_decode.m_hWnd)
		m_ED_decode.SetWindowPos(NULL,0,0,cx,cy-45,SWP_NOMOVE|SWP_NOZORDER);	
}



/////////////////////////////////////////////////////////////////////////////
void  CFormLTxt::SetData(_entry *pData)
{
	m_pEntry = pData;
		
	if (!pData) return;

	char *pBuffer;
	ULONG   iSize;
  _ltext Data;

	BOOL bEnable = (pData->compressed==1);
	
  pData->GetFile(&pBuffer,&iSize);
  Data.DecodeLText(pBuffer,iSize);  

	Display(Data);

}
  
/////////////////////////////////////////////////////////////////////////////
void CFormLTxt::Display(_ltext& Data) 
{			
	m_ED_decode.SetWindowText(Data.text);
}

void CFormLTxt::OnApply() 
{
 	CSave	* pSave = GetDocument()->GetSave();	 
	if (!pSave) return;
	

 	_entry* pData = m_pEntry;
	if (!pData) return;

  char *pInput;
	int  iSize;
  _ltext Data;
    
  m_ED_decode.GetWindowText(Data.text);

  if (Data.EncodeLText(&pInput,&iSize))  
    pSave->UpdateInput((unsigned char*)pInput,iSize,pData);       
}
