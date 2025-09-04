// FormRichEdit.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgProgress.h"
#include "FormRichEdit.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormRichEdit




IMPLEMENT_DYNCREATE(CFormRichEdit, CFormView)

CFormRichEdit::CFormRichEdit()
	: CFormView(CFormRichEdit::IDD)
{
	//{{AFX_DATA_INIT(CFormRichEdit)
	//}}AFX_DATA_INIT
  m_iCX = m_iCY = 0;
}

CFormRichEdit::~CFormRichEdit()
{
}

void CFormRichEdit::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormRichEdit)
	DDX_Control(pDX, RE_edit, m_RE_edit);
	DDX_Control(pDX, PB_raw, m_PB_raw);
	DDX_Control(pDX, PB_edit, m_PB_edit);
	DDX_Control(pDX, PB_decode, m_PB_decode);
	DDX_Control(pDX, PB_apply, m_PB_apply);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormRichEdit, CFormView)
	//{{AFX_MSG_MAP(CFormRichEdit)
	ON_WM_SIZE()
	ON_BN_CLICKED(PB_raw, OnRaw)
	ON_BN_CLICKED(PB_decode, OnDecode)
	ON_BN_CLICKED(PB_apply, OnApply)
	ON_BN_CLICKED(PB_edit, OnEdit)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_EDIT_CUT, OnEditCut)
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	ON_COMMAND(ID_EDIT_UNDO, OnEditUndo)
	ON_WM_CONTEXTMENU()
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_ADD_PROP,    OnAddProp)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormRichEdit message handlers

void CFormRichEdit::OnInitialUpdate() 
{  
	CFormView::OnInitialUpdate();
	
	OnSize(0,m_iCX,m_iCY);
	SetModified(FALSE);	
  m_RE_edit.SetReadOnly(TRUE);
  m_bLock = FALSE;
}

void CFormRichEdit::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;

	if (m_RE_edit.m_hWnd)
		m_RE_edit.SetWindowPos(NULL,0,40,cx,cy-40,SWP_NOZORDER);				
}

/////////////////////////////////////////////////////////////////////////////
void  CFormRichEdit::SetData(_entry *pData)
{
	m_pEntry = pData;
	if (!pData) return;

	char *pBuffer;
	ULONG   iSize;

	BOOL bEnable = (pData->compressed==1);
	m_PB_decode.EnableWindow(bEnable);
	m_PB_raw.EnableWindow(bEnable);
  m_RE_edit.LimitText(0x80000);
	                          
	SetModified(FALSE);
	
  pData->GetFile(&pBuffer,&iSize);	
	Display(pBuffer,iSize);
}

/////////////////////////////////////////////////////////////////////////////
void CFormRichEdit::Display(char *pBuffer, int iSize)
{
	CString csText;
	LPSTR szBuffer = csText.GetBufferSetLength(iSize);			
	for	(int iX = 0; iX < iSize; iX++)								
		szBuffer[iX] = (pBuffer[iX]==0)?'.':pBuffer[iX];					
	csText.ReleaseBuffer(iSize);			
			
	m_RE_edit.SetWindowText(csText);
	m_PB_edit.ShowWindow(SW_SHOW);
  if (m_pEntry->flag == FLG_LUA)
  {
    m_RE_edit.SetCommentFlag("--",NULL);    
    m_RE_edit.ParseAllLines(); 
  }
  if (m_pEntry->flag == FLG_INI && m_pEntry->filesize<15000)
  {
    m_RE_edit.SetCommentFlag(";",NULL);
    m_RE_edit.ParseAllLines();
  } 
}



/////////////////////////////////////////////////////////////////////////////
void CFormRichEdit::OnRaw() 
{
	CSave	* pSave = GetDocument()->GetSave();	 
	if (!pSave) return;

	_entry* pData = m_pEntry;
	if (!pData) return;

  char * pBuffer;
  ULONG  iSize;
  pData->GetRawFile(&pBuffer,&iSize);
	Display(pBuffer,iSize);	
}

/////////////////////////////////////////////////////////////////////////////
void CFormRichEdit::OnDecode() 
{
	CSave	* pSave = GetDocument()->GetSave();	 
	if (!pSave) return;

	_entry* pData = m_pEntry;
	if (!pData) return;
	
  char * pBuffer;
  ULONG    iSize;
  pData->GetFile(&pBuffer,&iSize);	
  Display(pBuffer,iSize);		
}

/////////////////////////////////////////////////////////////////////////////
void CFormRichEdit::OnApply() 
{
	CSave	* pSave = GetDocument()->GetSave();	 
	if (!pSave) return;

	_entry* pData = m_pEntry;
	if (!pData) return;
	
	CString csText;
	int iLength;
	
	m_RE_edit.GetWindowText(csText);	
	iLength = csText.GetLength();
  pSave->UpdateInput((unsigned char *)(LPCSTR)csText,iLength,pData);

	OnEdit();	
}

/////////////////////////////////////////////////////////////////////////////
void CFormRichEdit::OnEdit() 
{
  m_PB_decode.EnableWindow(!m_bLock);
	m_PB_raw.EnableWindow(!m_bLock);

	if (m_bLock)
	{		
		OnDecode();    
    m_bLock = FALSE;
		m_RE_edit.SetReadOnly(FALSE);
		m_PB_edit.SetWindowText("Rollback");
		m_PB_apply.ShowWindow(SW_SHOW);
	}
	else
	{
		OnDecode();   
    m_bLock = TRUE;
	  m_RE_edit.SetReadOnly(TRUE);
		m_PB_edit.SetWindowText("Edit");
		m_PB_apply.ShowWindow(SW_HIDE);
	}
}

/////////////////////////////////////////////////////////////////////////////
void CFormRichEdit::SetModified(BOOL bModified)
{		
  m_bLock = !bModified;
	if (!bModified) 
	{
		m_PB_edit.ShowWindow(SW_HIDE);
		m_PB_apply.ShowWindow(SW_HIDE);
		m_PB_edit.SetWindowText("Edit");
	}
}

/////////////////////////////////////////////////////////////////////////////
LRESULT CFormRichEdit::OnAddProp(WPARAM wParam, LPARAM lParam)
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

    m_RE_edit.GetWindowText(csTmp);
    m_RE_edit.SetWindowText(csTmp+csTxt);
  }

  return 1;
}

void CFormRichEdit::OnEditCopy() 
{
	m_RE_edit.Copy();	
}

void CFormRichEdit::OnEditCut() 
{
	m_RE_edit.Cut();	
}

void CFormRichEdit::OnEditPaste() 
{
	m_RE_edit.Paste();		
}

void CFormRichEdit::OnEditUndo() 
{
	m_RE_edit.Undo();		  
}

void CFormRichEdit::OnContextMenu(CWnd* pWnd, CPoint point) 
{
	CMenu Menu;		  	
	
	Menu.LoadMenu(IDR_EDIT);
	
  CMenu* popup = Menu.GetSubMenu(0);
	
	popup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this, NULL); 
}

BOOL CFormRichEdit::PreTranslateMessage(MSG* pMsg) 
{
 	return CFormView::PreTranslateMessage(pMsg);
}
