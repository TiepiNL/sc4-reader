// SaveProfile.cpp : implementation of the CSaveProfile class
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "saveprofile.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CSaveProfile::CSaveProfile(BOOL bIsUser)
{
	m_pSave = NULL;
  m_bIsUser = bIsUser;
  for (int iX = 0; iX < NB_FILTER; iX++)
    m_Profile.filter[iX] = 1;  
}

CSaveProfile::CSaveProfile()
{
  m_pSave = NULL;
  m_bIsUser = FALSE;
  for (int iX = 0; iX < NB_FILTER; iX++)
    m_Profile.filter[iX] = 1;  
}

CSaveProfile::~CSaveProfile()
{
}

CSave* CSaveProfile::GetSave()
{
  return m_pSave;
}

void CSaveProfile::SetSave(CSave *pSave)
{
  m_pSave = pSave;
}

BOOL CSaveProfile::IsUser()
{
  return m_bIsUser;
}

void CSaveProfile::SetProfileInfo(_profile_info* pProfile)
{
  if (pProfile)
    m_Profile = *pProfile;
}

_profile_info* CSaveProfile::GetProfileInfo()
{
  return &m_Profile;
}



/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
void CSaveProfileList::RemoveAt(POSITION position)
{
  CSave *pSave = GetAt(position).GetSave();
  CList<CSaveProfile,CSaveProfile&>::RemoveAt(position);
  delete pSave;
}

void CSaveProfileList::RemoveTail()
{
  CSave *pSave = GetTail().GetSave();
  CList<CSaveProfile,CSaveProfile&>::RemoveTail();
  delete pSave;
}

void CSaveProfileList::RemoveAll()
{
  POSITION pos,oldPos;
  for (pos = GetHeadPosition(); pos;)
  {
    oldPos = pos;
    GetNext(pos);
    RemoveAt(oldPos);    
  }
}