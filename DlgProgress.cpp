// DlgProgress.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "DlgProgress.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgProgress dialog


CDlgProgress::CDlgProgress(int iMaxStep, CWnd *pParent,LPCSTR szTitle)
	: CDialog(CDlgProgress::IDD,pParent)
{
	//{{AFX_DATA_INIT(CDlgProgress)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_iMaxStep = iMaxStep;	
	m_bCancel  = FALSE;
  m_csTitle  = szTitle;
}


void CDlgProgress::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgProgress)
	DDX_Control(pDX, PG_progress, m_PG_progress);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgProgress, CDialog)
	//{{AFX_MSG_MAP(CDlgProgress)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgProgress message handlers

BOOL CDlgProgress::OnInitDialog() 
{
	CDialog::OnInitDialog();
  if (!m_csTitle.IsEmpty())
    SetWindowText(m_csTitle);
	
	m_PG_progress.SetRange(0,m_iMaxStep);
	m_PG_progress.SetStep(1);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgProgress::OpenWindow()
{
	Create(IDD_PROGRESS);
	ShowWindow(SW_SHOW);
	CenterWindow();
  SetFocus();
}

void CDlgProgress::SetPos(int iStep)
{	
  if (m_hWnd)  
	  m_PG_progress.SetPos(iStep);		      
}

void CDlgProgress::OnCancel()
{
	m_bCancel = TRUE;
	CDialog::OnCancel();
}

/////////////////////////////////////////////////////////////////////////////
BOOL ProgressCallBack(long lpData, UINT iStep)
{
	CDlgProgress* pWnd = (CDlgProgress*)lpData;

	CWinApp* pApp = AfxGetApp();
	MSG msg;
#ifdef _DEBUG
	if (!pApp->m_nDisablePumpCount)
#endif
		while ( PeekMessage ( &msg, NULL, 0, 0, PM_NOREMOVE ))				
		  pApp->PumpMessage();	
	
	pWnd->SetPos(iStep);  

	if (pWnd->IsCancelled()) 
    return FALSE;	
	return TRUE;
}

