// HexEditDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "HexEditDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHexEditDlg dialog


CHexEditDlg::CHexEditDlg(unsigned char* pData, UINT iSize,CWnd * pParent)
	: CDialog(CHexEditDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CHexEditDlg)
	m_address = TRUE;
	m_hex = TRUE;
	m_ascii = TRUE;
	m_48 = TRUE;
	//}}AFX_DATA_INIT
	m_pData = pData;
	m_iSize = iSize;
	m_rRefEdit.SetRectEmpty();	
}

CHexEditDlg::~CHexEditDlg()
{
	if (m_pData)
		delete m_pData;
}


void CHexEditDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHexEditDlg)
	DDX_Control(pDX, IDOK, m_PB_ok);
	DDX_Control(pDX, IDCANCEL, m_PB_cancel);
	DDX_Control(pDX, IDC_CHECK4, m_FC_48);
	DDX_Control(pDX, IDC_CHECK3, m_FC_ascii);
	DDX_Control(pDX, IDC_CHECK2, m_FC_hex);
	DDX_Control(pDX, IDC_CHECK1, m_FC_address);
	DDX_Control(pDX, IDC_SLIDER1, m_slider);
	DDX_Control(pDX, IDC_HEXEDIT1, m_Edit);
	DDX_Check(pDX, IDC_CHECK1, m_address);
	DDX_Check(pDX, IDC_CHECK2, m_hex);
	DDX_Check(pDX, IDC_CHECK3, m_ascii);
	DDX_Check(pDX, IDC_CHECK4, m_48);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CHexEditDlg, CDialog)
	//{{AFX_MSG_MAP(CHexEditDlg)
	ON_BN_CLICKED(IDC_CHECK1, OnCheck1)
	ON_BN_CLICKED(IDC_CHECK2, OnCheck2)
	ON_BN_CLICKED(IDC_CHECK3, OnCheck3)
	ON_BN_CLICKED(IDC_CHECK4, OnCheck4)
	ON_WM_HSCROLL()
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHexEditDlg message handlers
// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.

BOOL CHexEditDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO: Add extra initialization here
	m_slider.SetRange(1, 16);
	m_slider.SetPos(8);

	m_Edit.SetData(m_pData,m_iSize);
	
	m_Edit.GetWindowRect(m_rRefEdit);
	ScreenToClient(m_rRefEdit); 

	return TRUE;  // return TRUE  unless you set the focus to a control
}


void CHexEditDlg::OnCheck1() 
{
	UpdateData(TRUE);
	m_Edit.SetOptions(m_address, m_hex, m_ascii, m_48);
	m_Edit.RedrawWindow();
}

void CHexEditDlg::OnCheck2() 
{
	UpdateData(TRUE);
	m_Edit.SetOptions(m_address, m_hex, m_ascii, m_48);
	m_Edit.RedrawWindow();
}

void CHexEditDlg::OnCheck3() 
{
	UpdateData(TRUE);
	m_Edit.SetOptions(m_address, m_hex, m_ascii, m_48);
	m_Edit.RedrawWindow();
}

void CHexEditDlg::OnCheck4() 
{
	UpdateData(TRUE);
	m_Edit.SetOptions(m_address, m_hex, m_ascii, m_48);
	m_Edit.RedrawWindow();
}

void CHexEditDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	m_Edit.SetBPR(m_slider.GetPos());
	m_Edit.RedrawWindow();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CHexEditDlg::OnCancel() 
{
	m_pData = NULL;	
	CDialog::OnCancel();
}


void CHexEditDlg::OnOK() 
{	
	m_pData = NULL;
	m_iSize = 0;
	int iLength = m_Edit.GetLength();
	if (iLength)
	{
		m_iSize = iLength;
		m_pData = new unsigned char[iLength];
		m_Edit.GetData(m_pData,m_iSize);
	}
	
	CDialog::OnOK();
}


void CHexEditDlg::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
	if (m_Edit.m_hWnd && m_rRefEdit.Width()>0)
	{
		int iCX = cx-m_rRefEdit.left;		
		int iCY = cy-m_rRefEdit.top;				
		m_Edit.SetWindowPos(NULL,0,0,iCX-10,iCY-10,SWP_NOMOVE|SWP_NOZORDER);			
	}	
}

