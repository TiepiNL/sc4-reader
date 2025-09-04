// DlgTemplate.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgTemplate.h"
#include "markup.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgTemplate dialog


CDlgTemplate::CDlgTemplate(CReaderDoc *pDoc,CWnd* pParent /*=NULL*/)
	: CDialog(CDlgTemplate::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgTemplate)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pDoc = pDoc;
}


void CDlgTemplate::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgTemplate)
	DDX_Control(pDX, LC_index, m_LC_index);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgTemplate, CDialog)
	//{{AFX_MSG_MAP(CDlgTemplate)
	ON_NOTIFY(NM_DBLCLK, LC_index, OnDblclkindex)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgTemplate message handlers

BOOL CDlgTemplate::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
  CRect rect;
	m_LC_index.GetClientRect(&rect);
	int nColIntervalF = rect.Width()/8; 
	
 	m_LC_index.InsertColumn(0, _T("Template"));
	m_LC_index.InsertColumn(1, _T("Filename"));

  m_LC_index.SetColumnWidth(0, nColIntervalF*2);							  
  m_LC_index.SetColumnWidth(1, nColIntervalF*6);	
  
  ListView_SetExtendedListViewStyle(m_LC_index.m_hWnd,LVS_EX_FULLROWSELECT);	

  ReadTemplate();
  DisplayTemplate();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

/////////////////////////////////////////////////////////////////////////////
void CDlgTemplate::ReadTemplate()
{
  CString csFileXml = m_pDoc->m_csPath+"template\\template.xml";

  m_aTemplate.RemoveAll();

  char *szFile;
  CFile File;
  CString csName,csFilename;
  if (File.Open(csFileXml,CFile::modeRead))
  {
     szFile = new char[File.GetLength()];
     File.Read(szFile,File.GetLength());

     CMarkup *pXML = new CMarkup(szFile);
     if (pXML->IsWellFormed())
     {   
        pXML->ResetPos();
        pXML->FindElem("template");         

        while (pXML->FindChildElem("file"))
        {           
           csName       = pXML->GetChildAttrib("name");
           csFilename   = pXML->GetChildAttrib("filename");

           _template Data;
           Data.name = csName;
           Data.filename = csFilename;
           m_aTemplate.AddTail(Data);
        }       
     }
     delete pXML;
     delete szFile;       
  }
  else
  {
    csName.Format("file '%s' not found",csFileXml);
    AfxMessageBox(csName);
  }
}


/////////////////////////////////////////////////////////////////////////////
void CDlgTemplate::DisplayTemplate()
{
  LVITEM		lvi;
  POSITION  pos,oldPos;
  _template *pData;
  int       iX;

  for (pos = m_aTemplate.GetHeadPosition(),iX=0; pos; iX++)
  {
    oldPos= pos;
    pData = &m_aTemplate.GetNext(pos);

    lvi.mask     = LVIF_TEXT | LVIF_PARAM;
    lvi.iItem    = iX;
	  lvi.iSubItem = 0;  				
		lvi.iImage   = 0;      
    lvi.lParam   = (long)oldPos;				
    lvi.pszText  = (LPSTR)(LPCSTR)pData->name;
		int iIdx = m_LC_index.InsertItem(&lvi);  
    m_LC_index.SetItemText(iIdx,1,pData->filename); 						
  }
}

/////////////////////////////////////////////////////////////////////////////
void CDlgTemplate::OnDblclkindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	OnOK();
	*pResult = 0;
}

/////////////////////////////////////////////////////////////////////////////
void CDlgTemplate::OnOK() 
{  
  POSITION posLC;
	posLC = m_LC_index.GetFirstSelectedItemPosition();
  if (posLC)
	{	   
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
		m_LC_index.GetItem(&lvi);	
    
    m_Template = m_aTemplate.GetAt((POSITION)lvi.lParam);        
  }

  CDialog::OnOK();
}

/////////////////////////////////////////////////////////////////////////////
