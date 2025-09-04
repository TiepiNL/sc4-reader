// ReaderView.cpp : implementation of the CReaderView class
//
// Part 2 : visual events & other menu processing events


#include "stdafx.h"
#include "Reader.h"
#include "resource.h"
#include "ximage.h"
#include "sim015.h"
#include "ReaderDoc.h"

#include "ModDialog.h"
#include "DlgProgress.h"
#include "DlgFilters.h"
#include "DlgFileInfo.h"
#include "DlgDatInfo.h"
#include "DlgFindEx.h"
#include "DlgIdxAnalyser.h"
#include "DlgFiltersEx.h"
#include "DlgPropFind.h"
#include "DlgPropFindValue.h"
#include "DlgPropFindPCohort.h"
#include "DlgLotTexPreview.h"
#include "FrameExemplar.h"
#include "DlgDirectory.h"
#include "DlgInsertBatch.h"
#include "dlgtemplate.h"



#include "ReaderView.h"


//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void CReaderView::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	
	if (m_LC_file.m_hWnd)			
	{
		m_LC_file.SetWindowPos(NULL,0,0,cx,cy,SWP_NOZORDER);	
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void CReaderView::OnRclickfile(NMHDR* pNMHDR, LRESULT* pResult) 
{	
  CMenu Menu;		  
	CPoint point;
	GetCursorPos(&point); 
	BOOL bAdvanced = TRUE;
  
	Menu.LoadMenu(IDR_LCFILE);
	Menu.EnableMenuItem(ID_MENU_INSERT,bAdvanced?MF_ENABLED:MF_GRAYED);
	Menu.EnableMenuItem(ID_MENU_INSERTCOMPRESS,bAdvanced?MF_ENABLED:MF_GRAYED);
	Menu.EnableMenuItem(ID_MENU_REMOVEFILE,bAdvanced?MF_ENABLED:MF_GRAYED);
	Menu.EnableMenuItem(ID_MENU_COPYID,bAdvanced?MF_ENABLED:MF_GRAYED);
	Menu.EnableMenuItem(ID_MENU_PASTEID,bAdvanced?MF_ENABLED:MF_GRAYED);
  
	CMenu* popup = Menu.GetSubMenu(0);
	
	popup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this, NULL); 

	*pResult = 0;
}


//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void CReaderView::OnMenuGenInst() 
{
	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;
	
  POSITION     pos= NULL;
  int          iSelected(0);
  _entry       *pEntry;
  
  POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
	while (posLC)  
  {
  	LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
		m_LC_file.GetItem(&lvi);		
    pEntry = (_entry*)lvi.lParam;        
    if (pEntry)
    {
    	GUID guid;
      CoCreateGuid(&guid);  
      pEntry->SetInstance(guid.Data1);
      DisplayItem(pEntry,lvi.iItem);
    }
  }	
}

void CReaderView::OnMenuGenGroup() 
{
	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;
	
  POSITION     pos= NULL;
  int          iSelected(0);
  _entry       *pEntry;
  
  POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
	while (posLC)  
  {
  	LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
		m_LC_file.GetItem(&lvi);		
    pEntry = (_entry*)lvi.lParam;        
    if (pEntry)
    {
    	GUID guid;
      CoCreateGuid(&guid);  
      pEntry->SetInstance(guid.Data1);
      CoCreateGuid(&guid);  
      pEntry->SetGroup(guid.Data1);
      DisplayItem(pEntry,lvi.iItem);
    }
  }	
}


//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void CReaderView::OnMenuInsert() 
{
	InsertFile(FALSE);
}

void CReaderView::OnMenuInsertcompress() 
{
	InsertFile(TRUE);
}

void CReaderView::OnMenuInsertTemplate() 
{
  CDlgTemplate Dlg(GetDocument());
  if (Dlg.DoModal()==IDOK)
  {
   char drive[_MAX_DRIVE];
   char dir[_MAX_DIR];
   char fname[_MAX_FNAME];
   char ext[_MAX_EXT];
   CString csPath = Dlg.m_Template.filename;
   _splitpath(csPath, drive, dir, fname, ext );
   if (drive[0] == 0)
   {
      CReaderDoc *pDoc = GetDocument();
      csPath = pDoc->m_csPath + csPath;
   }
   InsertFile(csPath,FALSE);
  }
}

void CReaderView::OnMenuGoto() 
{
  Goto();	
}


void CReaderView::OnMenuSaveHeader() 
{
  OnSaveHeader(0);	
}

void CReaderView::OnMenuSaveHeaderTxt() 
{
  OnSaveHeader(1);
}
                   
void CReaderView::OnMenuInsertBatch() 
{
	
  CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;
	
  POSITION     pos= NULL;
  int          iSelected(0);
  
  POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
	if (posLC)  
  {
  	LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
		m_LC_file.GetItem(&lvi);		
    pos = pSave->GetPos((_entry*)lvi.lParam);    				
    iSelected = lvi.iItem;
  }

  CDlgInsertBatch dlg(pSave,pos);
	dlg.DoModal();
  if (dlg.m_bInsert)
  {
    OnUpdate(NULL,1,0);
    m_LC_file.SetItemState(iSelected, LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
	  m_LC_file.EnsureVisible(iSelected, FALSE);  
  }
}


//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////				
void CReaderView::OnOptionDisablePreview() 
{
	m_bPreview	= !m_bPreview;
}

void CReaderView::OnUpdateOptionDisablePreview(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(!m_bPreview);
}



//////////////////////////////////////////////////////////////////////
LRESULT CReaderView::OnSelEntry(WPARAM wParam, LPARAM lParam)
{
	switch (wParam)
	{
		case 1: /* lParam = POSITION */
			{
        BOOL bFound = FALSE;
				int iNB = m_LC_file.GetItemCount();
				for (int iX = 0; iX < iNB ;iX++)
				{
          _entry *pEntry = (_entry*)m_LC_file.GetItemData(iX);
          _entry *pEntryP= (_entry*)lParam;
					if (pEntry==pEntryP)
					{
						// unselect previous selection
						POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
						while (posLC)						
							m_LC_file.SetItemState(m_LC_file.GetNextSelectedItem(posLC),0, LVIS_SELECTED | LVIS_FOCUSED);						

						m_LC_file.SetItemState(iX, LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
						m_LC_file.EnsureVisible(iX, FALSE);
            bFound = TRUE;
						break;
					}
				}
        if (!bFound)
        {
           CString csPreview;
           _entry * pEntry;
           _entry * pEntryP;
           CSave	* pSave = GetDocument()->GetSave();
           if (!pSave) return 1;

           pEntryP= (_entry*)lParam;
           for (POSITION pos = pSave->m_aEntries.GetHeadPosition(); pos;)
           {
             pEntry = &pSave->m_aEntries.GetNext(pos);
             if (pEntry == pEntryP)
             {
               	LVITEM      lvi;
                csPreview    = ""; 
               	lvi.mask     = LVIF_TEXT | LVIF_PARAM;
            		lvi.iItem    = m_LC_file.GetItemCount();
            		lvi.iSubItem = 0;  
            		lvi.pszText  = (LPSTR)(LPCSTR)csPreview;
            		lvi.iImage   = 0;      
            		lvi.lParam   = (long)pEntry;
            		int iIdx = m_LC_file.InsertItem(&lvi);  	      	 
                 
                DisplayItem(pEntry,iIdx);
                break;
             }
           }

        }
			}
	}
	return 1;
}


