// TreePropertiesView.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "common.h"
#include "TreePropertiesView.h"
#include "TreePropertiesFrame.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



/////////////////////////////////////////////////////////////////////////////
// CTreePropertiesView

IMPLEMENT_DYNCREATE(CTreePropertiesView, CTreeListView)

CTreePropertiesView::CTreePropertiesView()
{
}

CTreePropertiesView::~CTreePropertiesView()
{
}


BEGIN_MESSAGE_MAP(CTreePropertiesView, CTreeListView)
	//{{AFX_MSG_MAP(CTreePropertiesView)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTreePropertiesView drawing

void CTreePropertiesView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: add draw code here
}



/////////////////////////////////////////////////////////////////////////////
// CTreePropertiesView message handlers

void CTreePropertiesView::OnInitialUpdate() 
{
	CTreeListView::OnInitialUpdate();  

  CTreeCtrl& ctrl = GetTreeCtrl();
	
	InsertColumn(0, _T("Property"), LVCFMT_LEFT, 200);
	InsertColumn(1, _T("Number"), LVCFMT_LEFT, 200);
  InsertColumn(2, _T("Type"), LVCFMT_LEFT, 100);
	InsertColumn(3, _T("Description"), LVCFMT_LEFT, 200);

  HTREEITEM hItem, hItem2;
  CString csCol;
 
  POSITION pos,pos2;
  _property_group *pGroup;
  _property_name *pName;

  for (pos = g_aProperties.GetHeadPosition(); pos;) 
 	{    
    pGroup = &g_aProperties.GetNext(pos); 
    hItem = ctrl.InsertItem(pGroup->group, 0, 1);
    for (pos2 = pGroup->properties.GetHeadPosition(); pos2;)     
    {
      pName = &pGroup->properties.GetNext(pos2);
      hItem2 = ctrl.InsertItem(pName->name, 0, 1, hItem);
      csCol.Format("0x%08X",pName->id);
    	SetSubItemText(hItem2, 1, csCol);
      SetSubItemText(hItem2, 2, GetNameFromType(pName->type));
	    SetSubItemText(hItem2, 3, pName->desc);
      ctrl.SetItemData(hItem2,pName->id);
    }
	}		
}

/////////////////////////////////////////////////////////////////////////////
BOOL CTreePropertiesView::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult) 
{
	LPNMHDR pNmhdr = (LPNMHDR)lParam;

  CTreeCtrl& ctrl = GetTreeCtrl();

  if(ctrl.m_hWnd == pNmhdr->hwndFrom)
	{
    if (pNmhdr->code == NM_DBLCLK)
    {
     // CTreePropertiesFrame *pFrame = (CTreePropertiesFrame*)GetParentFrame();
     // pFrame->OnSelectit();
     // pFrame->OnClose();
      return 1;
    }
  }
  return CTreeListView::OnNotify(wParam,lParam,pResult);
}



/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////      

HTREEITEM CTreePropertiesView::GetLastItem(CTreeCtrl& ctrl, HTREEITEM hItem )
{
        // Last child of the last child of the last child ...
        HTREEITEM htiNext;

        if( hItem == NULL ){
                // Get the last item at the top level
                htiNext = ctrl.GetRootItem();
                while( htiNext ){
                        hItem = htiNext;
                        htiNext = ctrl.GetNextSiblingItem( htiNext );
                }
        }

        while( ctrl.ItemHasChildren( hItem ) ){
                htiNext = ctrl.GetChildItem( hItem );
                while( htiNext ){
                        hItem = htiNext;
                        htiNext = ctrl.GetNextSiblingItem( htiNext );
                }
        }

        return hItem;
}

HTREEITEM CTreePropertiesView::GetPrevItem(CTreeCtrl& ctrl, HTREEITEM hItem )
{
        HTREEITEM       hti;

        hti = ctrl.GetPrevSiblingItem(hItem);
        if( hti == NULL )
                hti = ctrl.GetParentItem(hItem);
        else
                hti = GetLastItem(ctrl,hti);
        return hti;
}

HTREEITEM CTreePropertiesView::GetNextItem(CTreeCtrl& ctrl, HTREEITEM hItem )
{
        HTREEITEM       hti;

        if( ctrl.ItemHasChildren( hItem ) )
                return ctrl.GetChildItem( hItem );           // return first child
        else{
                // return next sibling item
                // Go up the tree to find a parent's sibling if needed.
                while( (hti = ctrl.GetNextSiblingItem( hItem )) == NULL ){
                        if( (hItem = ctrl.GetParentItem( hItem ) ) == NULL )
                                return NULL;
                }
        }
        return hti;
}


HTREEITEM CTreePropertiesView::FindItem(DWORD dwID, BOOL bDownDir /*= TRUE*/, HTREEITEM hItem /*= NULL*/)
{	
	
  CTreeCtrl& ctrl = GetTreeCtrl();

  HTREEITEM htiSel = hItem ? hItem : ctrl.GetSelectedItem();
	HTREEITEM htiCur = bDownDir ? GetNextItem(ctrl, htiSel ) : GetPrevItem(ctrl, htiSel );	

	if( htiCur == NULL )
	{
		if( bDownDir )  htiCur = ctrl.GetRootItem();
		else htiCur = GetLastItem(ctrl, NULL );
	}

	while( htiCur && htiCur != htiSel )
	{
    if (ctrl.GetItemData(htiCur)==dwID)
      return htiCur;		

		htiCur = bDownDir ? GetNextItem(ctrl, htiCur ) : GetPrevItem(ctrl, htiCur );
		if( htiCur == NULL )
		{
      return NULL;
			//if( bDownDir )  htiCur = ctrl.GetRootItem();
			//else htiCur = GetLastItem(ctrl, NULL );
		}
	}
	return NULL;
}

void CTreePropertiesView::Select(DWORD dwID)
{
   CTreeCtrl& ctrl = GetTreeCtrl();
   HTREEITEM   hFind,hParent;
   hFind = FindItem(dwID,TRUE,NULL);      
   if (hFind)
   {
     hParent = ctrl.GetParentItem(hFind);
     if (hParent)
      ctrl.Expand(hParent,TVE_EXPAND);  
     ctrl.SetFocus();     
     ctrl.SelectItem(hFind);
     ctrl.EnsureVisible(hFind);
   }
}

DWORD CTreePropertiesView::OnSelectit()
{
  CTreeCtrl& ctrl = GetTreeCtrl();
  HTREEITEM hItem;
  DWORD     dwID=0;

  hItem = ctrl.GetSelectedItem();
  if (hItem)  
    dwID = ctrl.GetItemData(hItem);
  
  return dwID;
}