// DlgInsertBatch.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "DlgInsertBatch.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgInsertBatch dialog


CDlgInsertBatch::CDlgInsertBatch(CSave	* pSave,POSITION pos,CWnd* pParent /*=NULL*/)
	: CDialog(CDlgInsertBatch::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgInsertBatch)
	m_ED_exemple = _T("");
	//}}AFX_DATA_INIT
  m_pos     = pos;
  m_bInsert = FALSE;
  m_pSave   = pSave;
}


void CDlgInsertBatch::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgInsertBatch)
	DDX_Control(pDX, ED_filename, m_ED_filename);
	DDX_Text(pDX, ED_exemple, m_ED_exemple);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgInsertBatch, CDialog)
	//{{AFX_MSG_MAP(CDlgInsertBatch)
	ON_BN_CLICKED(BT_process, OnProcess)
	ON_BN_CLICKED(PB_browse, OnBrowse)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgInsertBatch message handlers

BOOL CDlgInsertBatch::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_ED_exemple = "CA63E2A3\t4A5E8EF6\t01234567\tc:\\simcity\\file.lua\tY\r\n5AD0E817\tBADB57F1\t47087960\tc:\\simcity\\bitmap.3dm\tN";

  UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgInsertBatch::OnBrowse() 
{
 CXFileDialog Dlg(TRUE);
	if (Dlg.DoModal()==IDOK) m_ED_filename.SetWindowText(Dlg.GetPathName());				
}

void CDlgInsertBatch::OnProcess() 
{
  CStringArray aFailed;
  CString csType,csGroup,csInstance,csFilename,csCompressed;  
  int iError(0);
  DWORD   dwType,dwGroup,dwInstance;
  char	 *stopstring;


  CString csRow;
  CStdioFile File;
  m_ED_filename.GetWindowText(csFilename);
  if (File.Open(csFilename, CFile::modeRead | CFile::typeText))
  {
    while (File.ReadString(csRow))
    {
      int iFind;
      iFind = csRow.Find('\t');  if (iFind == -1) { iError = 1; break; }
      csType= csRow.Left(iFind); csRow = csRow.Right(csRow.GetLength()-iFind-1);
      iFind = csRow.Find('\t');  if (iFind == -1) { iError = 1; break; }
      csGroup= csRow.Left(iFind); csRow = csRow.Right(csRow.GetLength()-iFind-1);
      iFind = csRow.Find('\t');  if (iFind == -1) { iError = 1; break; }
      csInstance= csRow.Left(iFind); csRow = csRow.Right(csRow.GetLength()-iFind-1);
      iFind = csRow.Find('\t');  if (iFind == -1) { iError = 1; break; }
      csFilename   = csRow.Left(iFind); csRow = csRow.Right(csRow.GetLength()-iFind-1);      
      csCompressed = csRow;
      csCompressed.MakeUpper();
      
      dwType     = strtoul(csType,&stopstring,16);
      dwGroup    = strtoul(csGroup,&stopstring,16);
      dwInstance = strtoul(csInstance,&stopstring,16);

      if (!m_pSave->AddFile(csFilename,m_pos,(csCompressed=="Y"),dwType,dwGroup,dwInstance,FALSE))
        aFailed.Add(csFilename);      
    }
    File.Close();
    if (iError == 1)
    {
      AfxMessageBox("Invalid batch format");
      iError = -1;
    }
    if (aFailed.GetSize())
    {
      csRow = "The following files have not been added :\n";
      for (int iX = 0; iX < aFailed.GetSize(); iX++)
      {
        csRow += aFailed.GetAt(iX);
        csRow += "\n";
      }
      AfxMessageBox(csRow);
    }
    else if (iError != -1)
    {
      m_bInsert = TRUE;
      AfxMessageBox("All files inserted");      
    }
    m_pSave->RebuildDirectory();    
  }
}


