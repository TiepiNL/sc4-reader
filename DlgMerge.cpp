// DlgMerge.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgMerge.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgMerge dialog


CDlgMerge::CDlgMerge(int iMode,CReaderDoc* pDoc)
	: CDialog(CDlgMerge::IDD, NULL)
{
	//{{AFX_DATA_INIT(CDlgMerge)
	//}}AFX_DATA_INIT
  m_iMode = iMode;
  m_pDoc  = pDoc;
  m_bModif= FALSE;
}


void CDlgMerge::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgMerge)
	DDX_Control(pDX, LB_list, m_LB_list);
	DDX_Control(pDX, ED_output_filename, m_ED_output);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgMerge, CDialog)
	//{{AFX_MSG_MAP(CDlgMerge)
	ON_BN_CLICKED(PB_merge, OnMerge)
	ON_BN_CLICKED(PB_file1, OnFile1)
	ON_BN_CLICKED(PB_output, OnOutput)
	ON_BN_CLICKED(PB_remove, OnRemove)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgMerge message handlers

BOOL CDlgMerge::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	if (m_iMode) 
    m_ED_output.EnableWindow(FALSE);     
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

static char BASED_CODE szFilter[] = "DAT Files (*.dat;*.SC4lot;*.SC4Model;*.SC4Desc;*.sc4)|*.dat;*.SC4lot;*.SC4Model;*.SC4Desc;*.sc4|All Files (*.*)|*.*||";

void CDlgMerge::OnFile1() 
{
  char buffer[64000];
  int  bufferlen = 64000;
  memset(buffer,0,64000);

  CString csFile1;
  CXFileDialog dlg(TRUE, "dat", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_ALLOWMULTISELECT,szFilter);
  dlg.m_ofn.lpstrFile = buffer;
  dlg.m_ofn.nMaxFile = bufferlen;
  if (dlg.DoModal()==IDOK)
  {
    POSITION posDlg = dlg.GetStartPosition();
    while (posDlg)
    {
      csFile1 = dlg.GetNextPathName(posDlg);
      m_LB_list.AddString(csFile1);
    }  
  }		
}


void CDlgMerge::OnRemove() 
{
	int iSel = m_LB_list.GetCurSel();
  if (iSel != LB_ERR)
    m_LB_list.DeleteString(iSel);	
}


void CDlgMerge::OnOutput() 
{
	CString csOutput;
	CXFileDialog dlg(FALSE, "dat", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST,szFilter);
	if (dlg.DoModal()==IDOK)
  {
    csOutput = dlg.GetPathName();
    m_ED_output.SetWindowText(csOutput);
  }	
}


void CDlgMerge::OnMerge() 
{
	CString csOutput,csFile;
  CSave   *pFile=NULL,*pOutput=NULL;
  _entry  *pEntry;
  _option Option;
  POSITION pos;
	  
  m_ED_output.GetWindowText(csOutput);
  if (m_iMode == 0 && csOutput.IsEmpty()) 
  {
    AfxMessageBox("You must enter an output filename");
    return;
  }
  
  char drive[_MAX_DRIVE];
  char dir[_MAX_DIR];
  char fname[_MAX_FNAME];
  char ext[_MAX_EXT];
  _splitpath( csOutput, drive, dir, fname, ext );
  if (!ext[0]) csOutput += ".dat";

  if (m_iMode == 0)
  {
    pOutput = new CSave(csOutput,&Option);
    pOutput->Create();  
  }
  else
    pOutput = m_pDoc->GetSave();

  for (int iX = 0; iX < m_LB_list.GetCount(); iX++)
  {
    m_LB_list.GetText(iX,csFile);
    if (csFile.IsEmpty()) continue;
    pFile = new CSave(csFile,&Option);
    pFile->Read();
    for (pos = pFile->m_aEntries.GetHeadPosition(); pos;)
    {     
      pEntry = &pFile->m_aEntries.GetNext(pos);          
      if (pEntry->flag == FLG_DIR) continue;
      pOutput->AddEntry(pEntry);          
    }
    delete pFile;
  }      
  pOutput->RebuildDirectory();

  if (m_iMode == 0)
  {
    pOutput->Save(csOutput);  
    delete pOutput;
  }

  m_bModif = TRUE;
  AfxMessageBox("Done");
}


