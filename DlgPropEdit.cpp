//////////////////////////////////////////////////////////////////////
///////                                                        ///////
///////    Edit Exemplar Properties                            ///////
///////                                                        ///////
///////                                                        ///////
//////////////////////////////////////////////////////////////////////
// Resource ID : IDD_EX_PROP_EDIT
// DlgPropEdit.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "DlgPropEdit.h"
#include "common.h"
#include "TreePropertiesFrame.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgPropEdit dialog


CDlgPropEdit::CDlgPropEdit(LPCSTR szExemplar,_examplar_prop *pProp,BOOL bAdd,CWnd* pParent,BOOL bLock)
	: CDialog(CDlgPropEdit::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgPropEdit)
	m_ED_rep_val = 0;
	//}}AFX_DATA_INIT
	m_pProp = pProp;
	m_Prop  = *pProp;
	m_csExemplar = szExemplar;
	m_bAdd  = bAdd;
  m_bLock = bLock;
  m_pPropSel = NULL;
}


void CDlgPropEdit::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgPropEdit)
	DDX_Control(pDX, ST_default_rep, m_ST_default_rep);
	DDX_Control(pDX, BT_help, m_BT_help);
	DDX_Control(pDX, PB_apply, m_PB_apply);
	DDX_Control(pDX, ED_values, m_ED_values);
	DDX_Control(pDX, ST_default_type, m_ST_default_type);
	DDX_Control(pDX, PB_add, m_PB_add);
	DDX_Control(pDX, PB_del, m_PB_del);
	DDX_Control(pDX, CB_name, m_CB_name);
	DDX_Control(pDX, CB_type, m_CB_type);
	DDX_Control(pDX, ED_rep, m_ED_rep);
	DDX_Control(pDX, ED_name_value, m_ED_name_value);
	DDX_Text(pDX, ED_rep, m_ED_rep_val);
  DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgPropEdit, CDialog)
	//{{AFX_MSG_MAP(CDlgPropEdit)	
	ON_CBN_EDITCHANGE(CB_name, OnEditchangename)
	ON_BN_CLICKED(PB_add, OnAdd)
	ON_BN_CLICKED(PB_del, OnDel)
	ON_CBN_SELCHANGE(CB_type, OnSelchangetype)
	ON_CBN_SELCHANGE(CB_name, OnSelchangename)
	ON_BN_CLICKED(PB_apply, OnApply)
	ON_BN_CLICKED(BT_help, OnHelp)
	//}}AFX_MSG_MAP
  ON_NOTIFY(GVN_ENDLABELEDIT, FG_grid, OnGridEndEdit)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgPropEdit message handlers

BOOL CDlgPropEdit::OnInitDialog() 
{
  CDialog::OnInitDialog();
  
  CString csTmp;
  
  CRect rect;
  m_Grid.GetClientRect(&rect);
  int nColIntervalI = rect.Width(); 
    
  if (!m_csExemplar.IsEmpty())
  {
    GetWindowText(csTmp);
    SetWindowText(csTmp+CString(" : ")+m_csExemplar);
  }
    
  csTmp.Format("0x%08X",m_Prop.dwDesc);								
  m_ED_name_value.SetWindowText(csTmp);			
  csTmp.Format("%d",m_Prop.wRep);
  m_ED_rep.SetWindowText(csTmp);
  
   m_pPropSel = GetPropertyFromDesc(m_Prop.dwDesc);
   if (m_pPropSel)
   {
     csTmp.Format("%d %s",abs(m_pPropSel->count),(m_pPropSel->count<0)?" or more":"");
     m_ST_default_rep.SetWindowText(csTmp);
   }

  m_CB_name.SetItemData(m_CB_name.AddString("!Unknown!"),0);  

  _property_group *pGroup;
   POSITION pos,pos2;
  _property_name *pName;

   for (pos = g_aProperties.GetHeadPosition(); pos;) 
 	{
    pGroup = &g_aProperties.GetNext(pos);   
    for (pos2 = pGroup->properties.GetHeadPosition(); pos2;)     
    {
      pName = &pGroup->properties.GetNext(pos2);
      m_CB_name.SetItemData(m_CB_name.AddString(pName->name),(long)pName);	
    }
  }
 
  m_CB_type.SetItemData(m_CB_type.AddString("Sint32"),0x700);
  m_CB_type.SetItemData(m_CB_type.AddString("Float32"),0x900);
  m_CB_type.SetItemData(m_CB_type.AddString("Uint32"),0x300);
  m_CB_type.SetItemData(m_CB_type.AddString("string"),0xC00);
  m_CB_type.SetItemData(m_CB_type.AddString("Bool"),0xB00);
  m_CB_type.SetItemData(m_CB_type.AddString("Uint8"),0x100);
  m_CB_type.SetItemData(m_CB_type.AddString("Sint64"),0x800);


  if (m_bAdd)
  {    
    m_ED_name_value.SetReadOnly(FALSE);       
    
    m_Prop.wType = 0x700;           
    m_CB_name.SetCurSel(0);
    m_CB_type.SetCurSel(0);
  }
  else
  {
    if (m_CB_name.SelectString(-1,GetNameFromDesc(m_Prop.dwDesc))==LB_ERR)
      m_CB_name.SetCurSel(0);
    m_CB_type.SelectString(-1,GetNameFromType(m_Prop.wType)); 
    m_ST_default_type.SetWindowText(GetNameFromType(m_Prop.wType));
  }

  m_Grid.SetColumnCount(1);
  m_Grid.SetFixedRowCount(1);
  m_Grid.SetListMode();
  m_Grid.SetSingleRowSelection();
  m_Grid.SetItemText(0,0,"Values");
  m_Grid.SetColumnWidth(0,nColIntervalI-30);    
  
  DisplayRep();
  SetRep();	
	csTmp.Format("%d",m_Prop.wRep);
	m_ED_rep.SetWindowText(csTmp);  

  if (m_bLock)
  {
    m_CB_name.EnableWindow(FALSE);
    m_CB_type.EnableWindow(FALSE);
    m_ED_rep.EnableWindow(FALSE);
    m_ED_name_value.EnableWindow(FALSE);
  }

  m_BT_help.SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_inter)));

  if (m_Grid.GetRowCount())
  {   
    m_Grid.SetSelectedRange(0,0,0,0,TRUE,TRUE);
    m_Grid.SetFocusCell(0,0);        
    //m_Grid.GetFocus();
  }
  
  return TRUE;  // return TRUE unless you set the focus to a control
  // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgPropEdit::DisplayRep()
{
	CString  csTmp,csValue,csEdit;
	ULONGLONG llValue;
	long	   lValue;	
	int		   iX;
  char     cVal[4];  

	
  CCellRange Range = m_Grid.GetSelectedCellRange();
  m_Grid.DeleteNonFixedRows();

	switch (m_Prop.wType)
	{		
		case (0xC00):			
      m_Grid.InsertRow(m_Prop.csValue);						      
			break;
		case (0x800):
			for (iX = 0; iX < m_Prop.llValue.GetSize(); iX++)
			{
        csValue.Empty();
				llValue = m_Prop.llValue.GetAt(iX);
				lValue = (long)(llValue>>32);
				csTmp.Format("0x%08X",lValue);
				csValue += csTmp;
				llValue = m_Prop.llValue.GetAt(iX);
				csTmp.Format("%08X",(long)llValue);
				csValue += csTmp;
										
				m_Grid.InsertRow(csValue);						
			}
			break;
		case (0x900):
			for (iX = 0; iX < m_Prop.dwValue.GetSize(); iX++)
			{				  
          *(long*)cVal = m_Prop.dwValue.GetAt(iX);                                  
				  csTmp.Format("%lf",*(float*)cVal);                                 
				  m_Grid.InsertRow(csTmp);						
			}
			break;
		case (0x700): 		 
		case (0x300): 
			for (iX = 0; iX < m_Prop.dwValue.GetSize(); iX++)
			{
				csTmp.Format("0x%08X",m_Prop.dwValue.GetAt(iX));
				m_Grid.InsertRow(csTmp);						
			}
			break;
		case (0xB00): 
		case (0x100): 
			for (iX = 0; iX < m_Prop.dwValue.GetSize(); iX++)
			{
				csTmp.Format("0x%02X",m_Prop.dwValue.GetAt(iX));
				m_Grid.InsertRow(csTmp);						
			}
			break;
	}	
  m_Grid.Invalidate();
  m_Grid.SetSelectedRange(Range);
  m_Grid.SetFocus();
  m_Grid.SetFocusCell(Range.GetTopLeft());
  SetEditValues();
}

void CDlgPropEdit::SetRep()
{	
	CString csTmp;
	switch (m_Prop.wType)
	{
		case (0xC00):
			m_ED_rep.SetWindowText("0");
			m_ED_rep.SetReadOnly(TRUE);
			break;
		case (0x800):
			csTmp.Format("%d",m_Prop.llValue.GetSize());
			m_ED_rep.SetWindowText(csTmp);
			m_ED_rep.SetReadOnly(FALSE);
			break;
		case (0x700): 
		case (0x900): 
		case (0x300):
		case (0xB00): 
		case (0x100): 
			csTmp.Format("%d",m_Prop.dwValue.GetSize());
			m_ED_rep.SetWindowText(csTmp);
			m_ED_rep.SetReadOnly(FALSE);
			break;
	}	
  SetEditValues();
}

void CDlgPropEdit::SetEditValues()
{
  CString csTxt,csValues;
  int iRowCount = m_Grid.GetRowCount();
  for (int iX = 1; iX < iRowCount; iX++)
  {
     csTxt = m_Grid.GetItemText(iX,0);
     if (iX && (iX+1) != iRowCount) csTxt += ",";
     csValues += csTxt;
  }
  m_ED_values.SetWindowText(csValues);
}

void CDlgPropEdit::OnOK() 
{		
	if (!UpdateData()) return;

	CString csTmp;
	char *stopstring;
	int iIdx,iRep;

  iRep = m_Grid.GetRowCount()-1;
  m_ED_rep.GetWindowText(csTmp);  
  if (atoi(csTmp)!=iRep && (atoi(csTmp) > iRep || iRep > 1))
  {
    csTmp.Format("%d",iRep);
    m_ED_rep.SetWindowText(csTmp);
    AfxMessageBox("Rep. value is adjusted to the number of rows.\nNB : if there is only one row, the Rep may be 0 or 1.");
    return;
  }
  	
	m_ED_name_value.GetWindowText(csTmp);
	m_Prop.dwDesc = strtoul(csTmp,&stopstring,16);
	m_ED_rep.GetWindowText(csTmp);
	m_Prop.wRep   = (SHORT)strtoul(csTmp,&stopstring,10);
	    
  iIdx = m_CB_type.GetCurSel();
  m_Prop.wType = (WORD)m_CB_type.GetItemData(iIdx);

  switch (m_Prop.wType)
	{
		case (0xC00):
			m_Prop.dwValue.RemoveAll();
			m_Prop.llValue.RemoveAll();			
			break;
		case (0x800):
			m_Prop.csValue.Empty();
			m_Prop.dwValue.RemoveAll();			
			break;
		case (0x700): 
		case (0x900): 
		case (0x300):
		case (0xB00): 
		case (0x100): 
			m_Prop.csValue.Empty();
			m_Prop.llValue.RemoveAll();			
			break;
	}	
  
  if (m_Prop.wType != 0xC00)
	  m_Prop.w8    = (m_Prop.wRep)?0x80:0;		
  else
    m_Prop.w8    = 0x80;

	*m_pProp = m_Prop;
	CDialog::OnOK();
}

void CDlgPropEdit::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    	

  if (pItem)
	  GridEndEdit(pItem->iRow);

	DisplayRep();  
	*pResult = TRUE;
}

void CDlgPropEdit::GridEndEdit(int iRow)
{
  char *stopstring;
	CString csValue,csLoPart,csHiPart;
	int  iItem,iX;
	ULONGLONG llValue;
	long	 lValue;
	char     cVal[4];
	float    fValue;
	
						
		iItem	  = iRow-1;
		csValue	= m_Grid.GetItemText(iRow,0);
		
		switch (m_Prop.wType)
		{
			case (0xC00):
				m_Prop.csValue = csValue;
				break;
			case (0x800):
				{
				  iX = csValue.Find("x");
				  if (iX != -1)
					  csValue = csValue.Right(csValue.GetLength()-iX-1);
				  if (csValue>8)				  
					  csHiPart = csValue.Left(csValue.GetLength()-8);
				  csLoPart = csValue.Right(min(csValue.GetLength(),8));

				  llValue = strtoul(csHiPart,&stopstring,16);
				  llValue<<=32;
				  lValue  = strtoul(csLoPart,&stopstring,16);
				  llValue += lValue;				  
				  m_Prop.llValue.SetAt(iItem,llValue);	
				}
				break;
			case (0x900): 
				 fValue = (float)atof(csValue);
				 *(float*)cVal = fValue;
				 m_Prop.dwValue.SetAt(iItem,*(DWORD*)cVal);
				 break;

			case (0x700): 			
			case (0x300):
			case (0xB00): 
			case (0x100): 
				{
				  iX = csValue.Find("x");	// if x , base 16 else base 10
				  if (iX != -1)
				  {
				  	csValue = csValue.Right(csValue.GetLength()-iX-1);
				  	lValue = strtoul(csValue,&stopstring,16);
				  }
				  else
				  {
					  lValue = strtoul(csValue,&stopstring,10);
				  }				 				  
				  m_Prop.dwValue.SetAt(iItem,lValue);	
				}
				break;
		}
	
}


void CDlgPropEdit::OnSelchangename() 
{
	OnEditchangename();	
}

void CDlgPropEdit::OnEditchangename() 
{           
  _property_name *pPropName;
	CString csTmp;
	int iIdx = m_CB_name.GetCurSel();
	if (iIdx != -1)
	{
		DWORD dwType = 0;		
    pPropName    = (_property_name*)m_CB_name.GetItemData(iIdx);
    if (pPropName)
    {
      dwType = pPropName->id;
      m_ST_default_type.SetWindowText(GetNameFromType(pPropName->type));      

      for (int iX = 0; iX < m_CB_type.GetCount(); iX++)
      {
        if (m_CB_type.GetItemData(iX)==pPropName->type)
        {
          m_CB_type.SetCurSel(iX);
          break;
        }
      }      
    }
    else
    {
      m_ST_default_type.SetWindowText("N/A");
    }
		m_ED_name_value.SetReadOnly(iIdx!=0);
    if (iIdx != 0)
    {
		  csTmp.Format("0x%08X",dwType);
		  m_ED_name_value.SetWindowText(csTmp);
    }
	}
}

void CDlgPropEdit::OnAdd() 
{			
	if (m_Prop.wType == 0xC00 && m_Grid.GetFixedRowCount()==2)
	{
		AfxMessageBox("Only one value is allowed for 'String' type");
	    return;
	}
	       
  CCellRange Range = m_Grid.GetSelectedCellRange();
  m_Grid.InsertRow("");  
  m_Grid.SetSelectedRange(Range);
  m_Grid.SetFocus();
  m_Grid.SetFocusCell(Range.GetTopLeft());
	
	switch (m_Prop.wType)
	{		
		case (0x800):			
			m_Prop.llValue.Add(0);
			break;
		case (0x700): 
		case (0x900): 
		case (0x300):
		case (0xB00): 
		case (0x100): 
			m_Prop.dwValue.Add(0);			
			break;
	}	
	SetRep();	
  m_Grid.Invalidate();
}

void CDlgPropEdit::OnDel() 
{
  CCellRange cCell = m_Grid.GetSelectedCellRange();  
  if (cCell.Count())  		
	{
    int iRow = cCell.GetTopLeft().row;    
    m_Grid.DeleteRow(iRow);    
        
		switch (m_Prop.wType)
		{
			case (0xC00):
				m_Prop.csValue.Empty();	
				break;
			case (0x800):				
        if (m_Prop.llValue.GetSize()>iRow-1)
				  m_Prop.llValue.RemoveAt(iRow-1);
				break;
			case (0x700): 
			case (0x900): 
			case (0x300):
			case (0xB00): 
			case (0x100): 				
        if (m_Prop.dwValue.GetSize()>iRow-1)
				  m_Prop.dwValue.RemoveAt(iRow-1);
			break;
		}	
	}	
	SetRep();
  Invalidate();
}

void CDlgPropEdit::OnSelchangetype() 
{	  
	long lIdx = m_CB_type.GetCurSel();	
  m_Prop.wType    = (WORD)m_CB_type.GetItemData(lIdx);  	
	DisplayRep();
	SetRep();	  
}



void CDlgPropEdit::OnApply() 
{  
  CString csValues,csLeft,csTmp;
  int iFind,iRep(0);  

  m_Prop.csValue.Empty();	
  m_Prop.llValue.RemoveAll();
  m_Prop.dwValue.RemoveAll();

  CRect rect;
  m_Grid.GetClientRect(&rect);
  int nColIntervalI = rect.Width(); 

  m_ED_values.GetWindowText(csValues);
  iFind = csValues.Find(",");  
  m_Grid.DeleteAllItems();
  m_Grid.SetColumnCount(1);
  m_Grid.SetFixedRowCount(1);    
  m_Grid.SetItemText(0,0,"Values");
  m_Grid.SetColumnWidth(0,nColIntervalI);    
  
  if (m_Prop.wType == 0xC00)
  {
      m_Grid.InsertRow(csValues); 
      iRep++;
  }
  else
  {
     if (!csValues.IsEmpty())
     do
     {
        if (iFind != -1)
        {
         csLeft  = csValues.Left(iFind);
         csValues= csValues.Right(csValues.GetLength()-iFind-1);
        }
        else
        {
          csLeft = csValues;
          csValues.Empty();
        }     
        m_Grid.InsertRow(csLeft); 
        iRep++;
        
        switch (m_Prop.wType)
        {		
        		case (0x800):			
        			m_Prop.llValue.Add(0);
        			break;
        		case (0x700): 
        		case (0x900): 
        		case (0x300):
        		case (0xB00): 
        		case (0x100): 
        			m_Prop.dwValue.Add(0);			
        			break;
        }	
       
        iFind = csValues.Find(",");
     } 
     while (!csValues.IsEmpty());
  }

  m_ED_rep.GetWindowText(csTmp);  
  if ((atoi(csTmp) > iRep) || iRep > 1)
  {
    csTmp.Format("%d",iRep);
    m_ED_rep.SetWindowText(csTmp);
  }

  int iRowCount = m_Grid.GetRowCount();
  for (int iX = 1; iX < iRowCount; iX++)      
    GridEndEdit(iX);  
  
  DisplayRep();  
  Invalidate();
}

void CDlgPropEdit::OnHelp() 
{
  DWORD dwID = 0;
  int iIdx = m_CB_name.GetCurSel();
  if (iIdx != -1)
  {
     _property_name *pName;
     pName = (_property_name *)m_CB_name.GetItemData(iIdx);
     if (pName)
      dwID = pName->id;    
  }
	
  CTreePropertiesFrame * pFrame = new CTreePropertiesFrame(this);
  pFrame->Show();
  pFrame->SetSelectMenu();
  if (dwID)
    pFrame->Select(dwID);       
  dwID = pFrame->DoModal(this);   
	
  if (dwID)
  {
    _property_name* pPropSel = GetPropertyFromDesc(dwID);
    if (pPropSel)
    {
       m_CB_name.SelectString(-1,pPropSel->name);
       OnSelchangename();
    }
  }
}
