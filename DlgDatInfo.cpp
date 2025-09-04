//////////////////////////////////////////////////////////////////////
///////                                                        ///////
///////    Display DAT INFO                                    ///////
///////                                                        ///////
///////                                                        ///////
//////////////////////////////////////////////////////////////////////
// Resource ID : IDD_DAT_INFO
// DlgDatInfo.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "resource.h"
#include "sim015.h"
#include "ReaderDoc.h"                                     
#include "ModDialog.h"
#include "DlgDatInfo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNAMIC(CDlgDatInfo, CModDialog)

/////////////////////////////////////////////////////////////////////////////
// CDlgDatInfo dialog


CDlgDatInfo::CDlgDatInfo(CReaderDoc* pDoc,CWnd* pParent /*=NULL*/)
	: CModDialog(CDlgDatInfo::IDD,WM_USER_DATINFO,pDoc, pParent)
{
	//{{AFX_DATA_INIT(CDlgDatInfo)
	//}}AFX_DATA_INIT
}


void CDlgDatInfo::DoDataExchange(CDataExchange* pDX)
{
	CModDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgDatInfo)
	DDX_Control(pDX, ED_modified, m_ED_modified);
	DDX_Control(pDX, ED_created, m_ED_created);
	DDX_Control(pDX, ED_entries, m_ED_entries);
	DDX_Control(pDX, ED_location_idx, m_ED_location_idx);
	DDX_Control(pDX, ED_filename, m_ED_filename);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgDatInfo, CModDialog)
	//{{AFX_MSG_MAP(CDlgDatInfo)
	ON_WM_DESTROY()
  ON_WM_SYSCOMMAND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgDatInfo message handlers

BOOL CDlgDatInfo::OnInitDialog() 
{
	CModDialog::OnInitDialog();
	
	Display();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgDatInfo::Display()
{
	CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;	
	
	CString csEntries,csLocation,csCreated,csModified;
	csEntries.Format("%d",pSave->m_indexRecordEntryCount);
	m_ED_entries.SetWindowText(csEntries);
	csLocation.Format("%X",pSave->m_indexRecordPosition);
	m_ED_location_idx.SetWindowText(csLocation);
  
  CTime tCreated = (time_t)pSave->m_iCreated;
  csCreated = tCreated.Format("%A, %B %d, %Y at %H:%M:%S");
  m_ED_created.SetWindowText(csCreated);

  CTime tModified = (time_t)pSave->m_iUpdated;
  csModified = tModified.Format("%A, %B %d, %Y at %H:%M:%S");
  m_ED_modified.SetWindowText(csModified);
	
	m_ED_filename.SetWindowText(pSave->m_csFilename);
}

void CDlgDatInfo::OnDestroy() 
{
	CModDialog::OnDestroy();
	delete this;
  	
}

void CDlgDatInfo::Show()
{
  CModDialog::Show();
  Display();
}

void CDlgDatInfo::OnSysCommand( UINT nID, LPARAM lParam )
{	
  CModDialog::OnSysCommand(nID,lParam);
  if (nID == SC_CLOSE)   
    ShowWindow(SW_HIDE);
}

