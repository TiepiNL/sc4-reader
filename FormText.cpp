// FormText.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgProgress.h"
#include "FormText.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormText

IMPLEMENT_DYNCREATE(CFormText, CFormView)

CFormText::CFormText()
	: CFormView(CFormText::IDD)
{
	//{{AFX_DATA_INIT(CFormText)
	//}}AFX_DATA_INIT	
	m_ED_decode.m_bHex = FALSE;  
	m_iCX = m_iCY = 0;
}

CFormText::~CFormText()
{
}

void CFormText::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormText)
	DDX_Control(pDX, PB_edit, m_PB_edit);
	DDX_Control(pDX, PB_apply, m_PB_apply);
	DDX_Control(pDX, PB_raw, m_PB_raw);
	DDX_Control(pDX, PB_decode, m_PB_decode);
	DDX_Control(pDX, ED_decode, m_ED_decode);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormText, CFormView)
	//{{AFX_MSG_MAP(CFormText)
	ON_BN_CLICKED(PB_raw, OnRaw)
	ON_BN_CLICKED(PB_decode, OnDecode)
	ON_WM_SIZE()
	ON_BN_CLICKED(PB_apply, OnApply)
	ON_BN_CLICKED(PB_edit, OnEdit)
	//}}AFX_MSG_MAP
   ON_MESSAGE(WM_USER_ADD_PROP,    OnAddProp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////////////////////
void CFormText::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
			 
	OnSize(0,m_iCX,m_iCY);
	SetModified(FALSE);
}

void CFormText::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;

	if (m_ED_decode.m_hWnd)
		m_ED_decode.SetWindowPos(NULL,0,40,cx,cy-40,SWP_NOZORDER);						
}

/////////////////////////////////////////////////////////////////////////////
// CFormText message handlers
void  CFormText::SetData(_entry *pData)
{
	m_pEntry = pData;
		
	if (!pData) return;

	char *pBuffer;
	ULONG   iSize;

	BOOL bEnable = (pData->compressed==1);
	m_PB_decode.EnableWindow(bEnable);
	m_PB_raw.EnableWindow(bEnable);
	
	SetModified(FALSE);
	
  pData->GetFile(&pBuffer,&iSize);	
	Display(pBuffer,iSize);
}

/////////////////////////////////////////////////////////////////////////////
void CFormText::Display(char *pBuffer, int iSize)
{
	CString csText;
	LPSTR szBuffer = csText.GetBufferSetLength(iSize);			
	for	(int iX = 0; iX < iSize; iX++)								
		szBuffer[iX] = (pBuffer[iX]==0)?'.':pBuffer[iX];					
	csText.ReleaseBuffer(iSize);			
			
	m_ED_decode.SetWindowText(csText);
	m_PB_edit.ShowWindow(SW_SHOW);	
}




/////////////////////////////////////////////////////////////////////////////
void CFormText::OnRaw() 
{
	CSave	* pSave = GetDocument()->GetSave();	 
	if (!pSave) return;

	_entry* pData = m_pEntry;
	if (!pData) return;

  char *pBuffer;
  ULONG iSize;
  pData->GetRawFile(&pBuffer,&iSize);
	Display(pBuffer,iSize);	
}

/////////////////////////////////////////////////////////////////////////////
void CFormText::OnDecode() 
{
  CSave	* pSave = GetDocument()->GetSave();	 
	if (!pSave) return;

	_entry* pData = m_pEntry;
	if (!pData) return;

  char *pBuffer;
  ULONG   iSize;
  pData->GetFile(&pBuffer,&iSize);	
  Display(pBuffer,iSize);		
}

/////////////////////////////////////////////////////////////////////////////

void CFormText::OnApply() 
{
  CSave	* pSave = GetDocument()->GetSave();	 
	if (!pSave) return;

	_entry* pData = m_pEntry;
	if (!pData) return;
	
	CString csText;
	int iLength;

	//if (pData->file.input) delete pData->file.input; // delete the previous compressed text
	m_ED_decode.GetWindowText(csText);	
	iLength = csText.GetLength();
  pSave->UpdateInput((unsigned char *)(LPCSTR)csText,iLength,pData);

	OnEdit();	

}

void CFormText::OnEdit() 
{
	m_PB_decode.EnableWindow(!m_ED_decode.m_bLock);
	m_PB_raw.EnableWindow(!m_ED_decode.m_bLock);

	if (m_ED_decode.m_bLock)
	{		
		OnDecode();
		m_ED_decode.m_bLock = FALSE;
		m_PB_edit.SetWindowText("Rollback");
		m_PB_apply.ShowWindow(SW_SHOW);
	}
	else
	{
		OnDecode();
		m_ED_decode.m_bLock = TRUE;
		m_PB_edit.SetWindowText("Edit");
		m_PB_apply.ShowWindow(SW_HIDE);
	}
	
}


/////////////////////////////////////////////////////////////////////////////
void CFormText::SetModified(BOOL bModified)
{		
	m_ED_decode.m_bLock = !bModified;
	if (!bModified) 
	{
		m_PB_edit.ShowWindow(SW_HIDE);
		m_PB_apply.ShowWindow(SW_HIDE);
		m_PB_edit.SetWindowText("Edit");
	}
}

/////////////////////////////////////////////////////////////////////////////
LRESULT CFormText::OnAddProp(WPARAM wParam, LPARAM lParam)
{
  _examplar_prop *pProp = (_examplar_prop*)wParam;
  if (pProp)
  { 
    CString csTmp,csTxt;
      
    csTxt = CString("\r\n");
    csTmp.Format("0x%08X",pProp->dwDesc);				
    csTxt += csTmp;
    csTxt += CString(":{\"");
    csTmp =  GetNameFromDesc(pProp->dwDesc);			
    csTxt += csTmp;
    csTxt += CString("\"}=");
    csTxt += GetNameFromType(pProp->wType);
    csTxt += CString(":");
    csTmp.Format("%d",pProp->wRep);
    csTxt += csTmp;
    csTxt += CString(":{");
    csTxt += GetTextFromProp(pProp,TRUE);
    csTxt += CString("}");    

    m_ED_decode.GetWindowText(csTmp);
    m_ED_decode.SetWindowText(csTmp+csTxt);
  }

  return 1;
}

BOOL CFormText::PreTranslateMessage(MSG* pMsg) 
{
	return CFormView::PreTranslateMessage(pMsg);
}
