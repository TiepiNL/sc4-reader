// ModDialog.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "ModDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNAMIC(CModDialog, CDialog)

/////////////////////////////////////////////////////////////////////////////
// CModDialog dialog


CModDialog::CModDialog(int IDD,int lMessageID,CReaderDoc	* pDoc,CWnd* pParent)
	: CDialog(IDD, pParent)
{
	//{{AFX_DATA_INIT(CModDialog)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pDoc      = pDoc;
  m_pParent   = pParent;
  m_IDD       = IDD;
  m_lMessageID= lMessageID;
  m_pUserScreen= NULL;
  m_bNoSize    = FALSE;

}


void CModDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CModDialog)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CModDialog, CDialog)
	//{{AFX_MSG_MAP(CModDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CModDialog message handlers
void CModDialog::OpenWindow()
{
	//int iMaxSize,iLeft;
	//CRect rWnd,rParent;

	Create(m_IDD,m_pParent);
	//m_pParent->GetWindowRect(rParent);
	//GetWindowRect(rWnd);
	//iMaxSize = GetSystemMetrics(SM_CXFULLSCREEN);	
	//if (iMaxSize-100 < rParent.right-(rWnd.Width()*3/4))
	//  iLeft = rParent.left;
	//else
	//  iLeft = rParent.right-(rWnd.Width()*3/4);	   
	//SetWindowPos(NULL,iLeft,rWnd.top,0,0,SWP_NOSIZE|SWP_NOZORDER);
}

void CModDialog::Show()
{
	if (!m_hWnd)	
		OpenWindow();	
	ShowWindow(SW_SHOW);
	BringWindowToTop();
}

void CModDialog::Hide()
{
	if (!m_hWnd)
		OpenWindow();	
	ShowWindow(SW_HIDE);
}

void CModDialog::OnSysCommand( UINT nID, LPARAM lParam )
{
	if (nID == SC_CLOSE)
	{
		m_pParent->SendMessage(m_lMessageID,0,0);
	}
	CDialog::OnSysCommand(nID,lParam);
}

BOOL CModDialog::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
  CRuntimeClass *pClass = GetRuntimeClass();
	m_pUserScreen = new CUserScreen(pClass->m_lpszClassName,m_hWnd);
  m_pUserScreen->Resize(m_bNoSize);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CModDialog::OnDestroy() 
{
  if (m_pUserScreen) delete m_pUserScreen;

	CDialog::OnDestroy();	
}
