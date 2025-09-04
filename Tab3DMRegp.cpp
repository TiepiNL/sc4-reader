// Tab3DMRegp.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "Tab3DMRegp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTab3DMRegp dialog


CTab3DMRegp::CTab3DMRegp(CWnd* pParent /*=NULL*/)
	: CDialog(CTab3DMRegp::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTab3DMRegp)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CTab3DMRegp::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTab3DMRegp)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTab3DMRegp, CDialog)
	//{{AFX_MSG_MAP(CTab3DMRegp)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTab3DMRegp message handlers
