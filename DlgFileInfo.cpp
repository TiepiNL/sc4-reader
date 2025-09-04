//////////////////////////////////////////////////////////////////////
///////                                                        ///////
///////    Display File info                                   ///////
///////                                                        ///////
///////                                                        ///////
//////////////////////////////////////////////////////////////////////
// Resource ID : IDD_FILE_INFO
// DlgFileInfo.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "resource.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "ModDialog.h"
#include "DlgFileInfo.h"
#include "DlgEdit.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNAMIC(CDlgFileInfo, CModDialog)

/////////////////////////////////////////////////////////////////////////////
// CDlgFileInfo dialog


CDlgFileInfo::CDlgFileInfo(CReaderDoc* pDoc,CWnd* pParent /*=NULL*/)
	: CModDialog(CDlgFileInfo::IDD,WM_USER_FILEINFO,pDoc, pParent)
{
	//{{AFX_DATA_INIT(CDlgFileInfo)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_lFileLocation = 0;
	m_lSize		    = 0;
	m_lEntryLocation= 0;
	ZeroMemory(&m_cClipEntry,12);	
	m_pEntry  = NULL;
}


void CDlgFileInfo::DoDataExchange(CDataExchange* pDX)
{
	CModDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgFileInfo)
	DDX_Control(pDX, ED_entry_id_mem, m_ED_entry_id_mem);
	DDX_Control(pDX, ED_entry_id, m_ED_entry_id);
	DDX_Control(pDX, ED_clipboard, m_ED_clipboard);
	DDX_Control(pDX, ED_size, m_ED_size);
	DDX_Control(pDX, ED_location_entry, m_ED_location_entry);
	DDX_Control(pDX, ED_location, m_ED_location);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgFileInfo, CModDialog)
	//{{AFX_MSG_MAP(CDlgFileInfo)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(PB_entry, OnEditEntry)	
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgFileInfo message handlers

BOOL CDlgFileInfo::OnInitDialog() 
{
	CModDialog::OnInitDialog();
		
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}



void CDlgFileInfo::Refresh(_entry *pEntry)
{
	m_pEntry = pEntry;

	if (m_hWnd)
	{		
		char  cEntryID[12];
		int	  iX;

		CSave	* pSave = m_pDoc->GetSave();		
		if (!pSave || !m_pEntry) return;

		ZeroMemory(&cEntryID,12);
		
  	memcpy(cEntryID,pEntry->buffer,12);				

		CString csTmp,csClip;
		csTmp.Format("%X",m_lFileLocation);						
		m_ED_location.SetWindowText(csTmp);
		csTmp.Format("%d",m_lSize);
		m_ED_size.SetWindowText(csTmp);
		csTmp.Format("%X",m_lEntryLocation);						
		m_ED_location_entry.SetWindowText(csTmp);		

		for (iX = 0; iX < 12; iX++)
		{
			csTmp.Format("%02X",(unsigned char)m_cClipEntry[iX]);
			csClip+=csTmp+" ";
		}
		m_ED_clipboard.SetWindowText(csClip);
		

		csClip.Empty();
		for (iX = 0; iX < 12; iX++)
		{
			csTmp.Format("%02X",(unsigned char)cEntryID[iX]);			
      if (iX && (iX % 4)==0) csClip+="     ";
      csClip+=csTmp;      
		}
		m_ED_entry_id.SetWindowText(csClip);

    csClip.Empty();
		for (iX = 0; iX < 3; iX++)
		{
			csTmp.Format("%08X",*(long*)(cEntryID+iX*4));
			csClip+=csTmp;
       if (iX!=3) csClip+="     ";
		}
		m_ED_entry_id_mem.SetWindowText(csClip);

	}
}

void CDlgFileInfo::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CModDialog::OnShowWindow(bShow, nStatus);
	
	if (bShow)
		Refresh(m_pEntry);
}

void CDlgFileInfo::OnEditEntry() 
{
	CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave || !m_pEntry) return;

	_entry *pEntry;

	CDlgEdit dlg;	
	CString* aEntry[20] = { &dlg.m_ED_vbyte1,&dlg.m_ED_vbyte2,&dlg.m_ED_vbyte3,&dlg.m_ED_vbyte4,&dlg.m_ED_vbyte5,&dlg.m_ED_vbyte6,
						   &dlg.m_ED_vbyte7,&dlg.m_ED_vbyte8,&dlg.m_ED_vbyte9,&dlg.m_ED_vbyte10,&dlg.m_ED_vbyte11,&dlg.m_ED_vbyte12,
						   &dlg.m_ED_vbyte13,&dlg.m_ED_vbyte14,&dlg.m_ED_vbyte15,&dlg.m_ED_vbyte16,&dlg.m_ED_vbyte17,&dlg.m_ED_vbyte18,
						   &dlg.m_ED_vbyte19,&dlg.m_ED_vbyte20 };
	
	pEntry = m_pEntry;
	for (int iX = 0; iX<20 ; iX++)	
		aEntry[iX]->Format("%02X",(unsigned char)pEntry->buffer[iX]);	

  dlg.m_ED_vtype_mem.Format("%08x",*(DWORD*)(pEntry->buffer));
  dlg.m_ED_vgroup_mem.Format("%08x",*(DWORD*)(pEntry->buffer+4));
  dlg.m_ED_vinstance_mem.Format("%08x",*(DWORD*)(pEntry->buffer+8));

	if (dlg.DoModal()==IDOK)
	{
		char	 *stopstring;
    char cOldBuffer[12];
    memcpy(cOldBuffer,pEntry->buffer,12);
		
    if (dlg.m_bAddress)
    {
      CString csTmp;
      int iPos = dlg.m_ED_vtype_mem.Find("0x");       
      csTmp = (iPos != -1)?dlg.m_ED_vtype_mem.Right(dlg.m_ED_vtype_mem.GetLength()-2):dlg.m_ED_vtype_mem;              
      *(DWORD*)pEntry->buffer = strtoul(csTmp,&stopstring,16);
      iPos = dlg.m_ED_vgroup_mem.Find("0x");       
      csTmp = (iPos != -1)?dlg.m_ED_vgroup_mem.Right(dlg.m_ED_vgroup_mem.GetLength()-2):dlg.m_ED_vgroup_mem;      
      *(DWORD*)(pEntry->buffer+4) = strtoul(csTmp,&stopstring,16);
      iPos = dlg.m_ED_vinstance_mem.Find("0x");       
      csTmp = (iPos != -1)?dlg.m_ED_vinstance_mem.Right(dlg.m_ED_vinstance_mem.GetLength()-2):dlg.m_ED_vinstance_mem;      
      *(DWORD*)(pEntry->buffer+8) = strtoul(csTmp,&stopstring,16);
    }
    else
    {      
		  for (iX = 0; iX<20 ; iX++)						
			  pEntry->buffer[iX] = (char)strtol(*aEntry[iX],&stopstring,16);	
    }

    if (memcmp(cOldBuffer,pEntry->buffer,12)!=0)
      pSave->ChangeDirectoryEntry((char*)cOldBuffer,(char*)pEntry->buffer);

		Refresh(m_pEntry);
	}
}


