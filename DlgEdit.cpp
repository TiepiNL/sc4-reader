//////////////////////////////////////////////////////////////////////
///////                                                        ///////
///////    Display & Edit File Header info                     ///////
///////                                                        ///////
///////                                                        ///////
//////////////////////////////////////////////////////////////////////
// Resource ID : IDD_FILE_EDIT
// DlgEdit.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "DlgEdit.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgEdit dialog


CDlgEdit::CDlgEdit()
	: CDialog(CDlgEdit::IDD, NULL)
{
	//{{AFX_DATA_INIT(CDlgEdit)
	m_ED_vbyte1 = _T("");
	m_ED_vgroup_mem = _T("");
	m_ED_vinstance_mem = _T("");
	m_ED_vtype_mem = _T("");
	//}}AFX_DATA_INIT
}


void CDlgEdit::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgEdit)
	DDX_Control(pDX, RB_byte, m_RB_byte);
	DDX_Control(pDX, ED_type_mem, m_ED_type_mem);
	DDX_Control(pDX, ED_instance_mem, m_ED_instance_mem);
	DDX_Control(pDX, ED_group_mem, m_ED_group_mem);
	DDX_Control(pDX, ED_byte1,  m_ED_byte1);
	DDX_Control(pDX, ED_byte2,  m_ED_byte2);
	DDX_Control(pDX, ED_byte3,  m_ED_byte3);
	DDX_Control(pDX, ED_byte4,  m_ED_byte4);
	DDX_Control(pDX, ED_byte5,  m_ED_byte5);
	DDX_Control(pDX, ED_byte6,  m_ED_byte6);
	DDX_Control(pDX, ED_byte7,  m_ED_byte7);
	DDX_Control(pDX, ED_byte8,  m_ED_byte8);
	DDX_Control(pDX, ED_byte9,  m_ED_byte9);
	DDX_Control(pDX, ED_byte10, m_ED_byte10);
	DDX_Control(pDX, ED_byte11, m_ED_byte11);
	DDX_Control(pDX, ED_byte12, m_ED_byte12);
	DDX_Control(pDX, ED_byte13, m_ED_byte13);
	DDX_Control(pDX, ED_byte14, m_ED_byte14);
	DDX_Control(pDX, ED_byte15, m_ED_byte15);
	DDX_Control(pDX, ED_byte16, m_ED_byte16);
	DDX_Control(pDX, ED_byte17, m_ED_byte17);
	DDX_Control(pDX, ED_byte18, m_ED_byte18);
	DDX_Control(pDX, ED_byte19, m_ED_byte19);
	DDX_Control(pDX, ED_byte20, m_ED_byte20);
	DDX_Text(pDX, ED_byte1, m_ED_vbyte1);
	DDV_MaxChars(pDX, m_ED_vbyte1, 2);
	DDX_Text(pDX, ED_byte2, m_ED_vbyte2);
	DDV_MaxChars(pDX, m_ED_vbyte2, 2);
	DDX_Text(pDX, ED_byte3, m_ED_vbyte3);
	DDV_MaxChars(pDX, m_ED_vbyte3, 2);
	DDX_Text(pDX, ED_byte4, m_ED_vbyte4);
	DDV_MaxChars(pDX, m_ED_vbyte4, 2);
	DDX_Text(pDX, ED_byte5, m_ED_vbyte5);
	DDV_MaxChars(pDX, m_ED_vbyte5, 2);
	DDX_Text(pDX, ED_byte6, m_ED_vbyte6);
	DDV_MaxChars(pDX, m_ED_vbyte6, 2);
	DDX_Text(pDX, ED_byte7, m_ED_vbyte7);
	DDV_MaxChars(pDX, m_ED_vbyte7, 2);
	DDX_Text(pDX, ED_byte8, m_ED_vbyte8);
	DDV_MaxChars(pDX, m_ED_vbyte8, 2);
	DDX_Text(pDX, ED_byte9, m_ED_vbyte9);	
	DDV_MaxChars(pDX, m_ED_vbyte9, 2);
	DDX_Text(pDX, ED_byte10, m_ED_vbyte10);
	DDV_MaxChars(pDX, m_ED_vbyte10, 2);
	DDX_Text(pDX, ED_byte11, m_ED_vbyte11);
	DDV_MaxChars(pDX, m_ED_vbyte11, 2);
	DDX_Text(pDX, ED_byte12, m_ED_vbyte12);
	DDV_MaxChars(pDX, m_ED_vbyte12, 2);
	DDX_Text(pDX, ED_byte13, m_ED_vbyte13);
	DDV_MaxChars(pDX, m_ED_vbyte13, 2);
	DDX_Text(pDX, ED_byte14, m_ED_vbyte14);
	DDV_MaxChars(pDX, m_ED_vbyte14, 2);
	DDX_Text(pDX, ED_byte15, m_ED_vbyte15);
	DDV_MaxChars(pDX, m_ED_vbyte15, 2);
	DDX_Text(pDX, ED_byte16, m_ED_vbyte16);
	DDV_MaxChars(pDX, m_ED_vbyte16, 2);
	DDX_Text(pDX, ED_byte17, m_ED_vbyte17);
	DDV_MaxChars(pDX, m_ED_vbyte17, 2);
	DDX_Text(pDX, ED_byte18, m_ED_vbyte18);	
	DDV_MaxChars(pDX, m_ED_vbyte18, 2);
	DDX_Text(pDX, ED_byte19, m_ED_vbyte19);
	DDV_MaxChars(pDX, m_ED_vbyte19, 2);
	DDX_Text(pDX, ED_byte20, m_ED_vbyte20);				
	DDV_MaxChars(pDX, m_ED_vbyte20, 2);	
	DDX_Text(pDX, ED_group_mem, m_ED_vgroup_mem);
	DDX_Text(pDX, ED_instance_mem, m_ED_vinstance_mem);
	DDX_Text(pDX, ED_type_mem, m_ED_vtype_mem);
  DDX_Control(pDX, RB_addr_mem, m_RB_addr_mem);  
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgEdit, CDialog)
	//{{AFX_MSG_MAP(CDlgEdit)
	ON_EN_SETFOCUS(ED_byte1, OnByte)
	ON_EN_SETFOCUS(ED_group_mem, OnMem)
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_EDIT_CUT, OnEditCut)
	ON_EN_SETFOCUS(ED_byte10, OnByte)
	ON_EN_SETFOCUS(ED_byte11, OnByte)
	ON_EN_SETFOCUS(ED_byte12, OnByte)
	ON_EN_SETFOCUS(ED_byte13, OnByte)
	ON_EN_SETFOCUS(ED_byte14, OnByte)
	ON_EN_SETFOCUS(ED_byte15, OnByte)
	ON_EN_SETFOCUS(ED_byte16, OnByte)
	ON_EN_SETFOCUS(ED_byte17, OnByte)
	ON_EN_SETFOCUS(ED_byte18, OnByte)
	ON_EN_SETFOCUS(ED_byte19, OnByte)
	ON_EN_SETFOCUS(ED_byte2, OnByte)
	ON_EN_SETFOCUS(ED_byte20, OnByte)
	ON_EN_SETFOCUS(ED_byte3, OnByte)
	ON_EN_SETFOCUS(ED_byte4, OnByte)
	ON_EN_SETFOCUS(ED_byte5, OnByte)
	ON_EN_SETFOCUS(ED_byte6, OnByte)
	ON_EN_SETFOCUS(ED_byte7, OnByte)
	ON_EN_SETFOCUS(ED_byte8, OnByte)
	ON_EN_SETFOCUS(ED_byte9, OnByte)
	ON_EN_SETFOCUS(ED_instance_mem, OnMem)
	ON_EN_SETFOCUS(ED_type_mem, OnMem)
	ON_COMMAND(ID_EDIT_UNDO, OnEditUndo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgEdit message handlers

BOOL CDlgEdit::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
  m_hAccel = LoadAccelerators(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME));

	UpdateData(FALSE);

  OnMem();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgEdit::OnOK()
{
	if (UpdateData())
		CDialog::OnOK();
}


void CDlgEdit::OnByte() 
{
	m_RB_byte.SetCheck(1);	
  m_RB_addr_mem.SetCheck(0);
  m_bAddress = FALSE;
}


void CDlgEdit::OnMem() 
{
  m_RB_byte.SetCheck(0);  
	m_RB_addr_mem.SetCheck(1);	
  m_bAddress = TRUE;
}

void CDlgEdit::OnEditPaste() 
{
  CWnd *pWnd = GetFocus();
  if (pWnd && strcmp(pWnd->GetRuntimeClass()->m_lpszClassName,"CEdit")==0)
    ((CEdit*)pWnd)->Paste();

 /* if (OpenClipboard() && ::IsClipboardFormatAvailable(CF_TEXT)) 
  {
    HANDLE hClipboardData = GetClipboardData(CF_TEXT);
    char *pchData = (char*)GlobalLock(hClipboardData);
    CString csClipboard = pchData;   
    GlobalUnlock(hClipboardData);
    CloseClipboard();
  }*/
}

void CDlgEdit::OnEditCopy() 
{
  CWnd *pWnd = GetFocus();
  if (pWnd && strcmp(pWnd->GetRuntimeClass()->m_lpszClassName,"CEdit")==0)
    ((CEdit*)pWnd)->Copy();	
}

void CDlgEdit::OnEditCut() 
{	
	CWnd *pWnd = GetFocus();
  if (pWnd && strcmp(pWnd->GetRuntimeClass()->m_lpszClassName,"CEdit")==0)
    ((CEdit*)pWnd)->Cut();	
}

void CDlgEdit::OnEditUndo() 
{
	CWnd *pWnd = GetFocus();
  if (pWnd && strcmp(pWnd->GetRuntimeClass()->m_lpszClassName,"CEdit")==0)
    ((CEdit*)pWnd)->Undo();		
}

BOOL CDlgEdit::PreTranslateMessage(MSG* pMsg) 
{
 if (pMsg->message >= WM_KEYFIRST && pMsg->message <= WM_KEYLAST)  
 {
   if (::TranslateAccelerator(m_hWnd, m_hAccel, pMsg)) 
        return(TRUE);
 }
	
	return CDialog::PreTranslateMessage(pMsg);
}



