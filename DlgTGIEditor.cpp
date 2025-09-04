// DlgTGIEditor.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgTGIEditor.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgTGIEditor dialog


CDlgTGIEditor::CDlgTGIEditor(CReaderDoc	* pDoc,CWnd* pParent /*=NULL*/)
	: CDialog(CDlgTGIEditor::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgTGIEditor)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pDoc = pDoc;
  m_bMod = FALSE;
}


void CDlgTGIEditor::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgTGIEditor)
	DDX_Control(pDX, LC_index, m_LC_index);
	DDX_Control(pDX, ED_type, m_ED_type);
	DDX_Control(pDX, ED_instance, m_ED_instance);
	DDX_Control(pDX, ED_group, m_ED_group);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgTGIEditor, CDialog)
	//{{AFX_MSG_MAP(CDlgTGIEditor)
	ON_BN_CLICKED(PB_apply, OnApply)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgTGIEditor message handlers

BOOL CDlgTGIEditor::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
  CRect rect;
	m_LC_index.GetClientRect(&rect);
	int nColIntervalI = rect.Width()/3; 
  
  m_LC_index.InsertColumn(0, _T("Type"));
	m_LC_index.InsertColumn(1, _T("Group"));
	m_LC_index.InsertColumn(2, _T("Instance"));		
  m_LC_index.SetColumnWidth(0, nColIntervalI);
	m_LC_index.SetColumnWidth(1, nColIntervalI);							  
	m_LC_index.SetColumnWidth(2, nColIntervalI);  
  
  ListView_SetExtendedListViewStyle(m_LC_index.m_hWnd,LVS_EX_FULLROWSELECT);
	
  m_ED_type.SetMaxChars(8);
  m_ED_group.SetMaxChars(8);
  m_ED_instance.SetMaxChars(8);
  m_ED_type.SetValidChar(_T("0123456789ABCDEF#"));
  m_ED_group.SetValidChar(_T("0123456789ABCDEF#"));
  m_ED_instance.SetValidChar(_T("0123456789ABCDEF#"));  
  m_ED_type.SetDefaultValue("########");
  m_ED_group.SetDefaultValue("########");
  m_ED_instance.SetDefaultValue("########");
  m_ED_type.SetText(NULL);
  m_ED_group.SetText(NULL);
  m_ED_instance.SetText(NULL);
  m_LC_index.SetFocus();

  Display();
  

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgTGIEditor::Display()
{
  CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;

  m_LC_index.DeleteAllItems();			

  int iIdx = 0;
  CString    csType,csGroup,csInstance;
  DWORD      dwType,dwGroup,dwInstance;
  POSITION    pos,oldPos;
  _entry *pEntry;
  BOOL    bFound = FALSE;
  for (pos = pSave->m_aEntries.GetHeadPosition(); pos && !bFound;)
  {
      oldPos = pos;
      pEntry = &pSave->m_aEntries.GetNext(pos);   
      if (pEntry->GetType() == ENT_DIR) continue;

      dwType     = *(long*)(pEntry->buffer);
      dwGroup    = *(long*)(pEntry->buffer+4);
      dwInstance = *(long*)(pEntry->buffer+8);  
      csType.Format("0x%08x",dwType);
      csGroup.Format("0x%08x",dwGroup);
      csInstance.Format("0x%08x",dwInstance);
      iIdx = m_LC_index.InsertItem(iIdx,csType);          
      m_LC_index.SetItemText(iIdx,1,csGroup);    			
      m_LC_index.SetItemText(iIdx,2,csInstance);    			
      m_LC_index.SetItemData(iIdx,(long)pEntry);
  }
}

void CDlgTGIEditor::OnApply() 
{
  
  POSITION pos = m_LC_index.GetFirstSelectedItemPosition();
  if (!pos)
  {
    AfxMessageBox("You must select at least one entry");
  }
  else
  {
    CString csType,csGroup,csInstance;

    m_ED_type.GetWindowText(csType);
    m_ED_group.GetWindowText(csGroup);
    m_ED_instance.GetWindowText(csInstance);

    if (csType.IsEmpty() && csGroup.IsEmpty() && csInstance.IsEmpty())
      return;

   
    CString    csTypeA,csGroupA,csInstanceA;
    DWORD      dwTypeA,dwGroupA,dwInstanceA;


    char cOldBuffer[12];
    char * stopstring;
    _entry *pEntry;
    while (pos)
    {
      int nItem = m_LC_index.GetNextSelectedItem(pos);      
      pEntry = (_entry*)m_LC_index.GetItemData(nItem);
      if (pEntry)
      {        
          memcpy(cOldBuffer,pEntry->buffer,12);

          dwTypeA     = *(long*)(pEntry->buffer);
          dwGroupA    = *(long*)(pEntry->buffer+4);
          dwInstanceA = *(long*)(pEntry->buffer+8);  
          csTypeA.Format("%08x",dwTypeA);
          csGroupA.Format("%08x",dwGroupA);
          csInstanceA.Format("%08x",dwInstanceA);

          int iLength;
          if (!csType.IsEmpty())
          {  
            iLength = min(csType.GetLength(),8);  
            for (int iX = 0; iX < iLength; iX++)
              if (csType[iX] != '#') 
                csTypeA.SetAt(iX,(char)csType[iX]);
          }
          if (!csGroup.IsEmpty())
          {  
            iLength = min(csGroup.GetLength(),8);  
            for (int iX = 0; iX < iLength; iX++)
              if (csGroup[iX] != '#')  
                csGroupA.SetAt(iX,(char)csGroup[iX]);                
          }
          if (!csInstance.IsEmpty())
          {  
            iLength = min(csInstance.GetLength(),8);  
            for (int iX = 0; iX < iLength; iX++)
              if (csInstance[iX] != '#')  
                csInstanceA.SetAt(iX,(char)csInstance[iX]);                
          }
          dwTypeA = strtoul(csTypeA,&stopstring,16);
          dwGroupA = strtoul(csGroupA,&stopstring,16);
          dwInstanceA = strtoul(csInstanceA,&stopstring,16);
          m_bMod = TRUE;

          *(long*)(pEntry->buffer)    =  dwTypeA;
          *(long*)(pEntry->buffer+4)  =  dwGroupA;   
          *(long*)(pEntry->buffer+8)  =  dwInstanceA;           
          pEntry->SetType(dwTypeA);
          pEntry->SetGroup(dwGroupA);
      }
    }    
    CSave	* pSave = m_pDoc->GetSave();		
    pSave->RebuildDirectory();
    Display();
  }
}
