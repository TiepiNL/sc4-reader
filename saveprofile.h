// SaveProfile.h : interface of the CSaveProfile class
//
/////////////////////////////////////////////////////////////////////////////


#if !defined(AFX_SAVEPROFILE_H__B44F056A_8F2F_499E_916C_09E949B302D6__INCLUDED_)
#define AFX_SAVEPROFILE_H__B44F056A_8F2F_499E_916C_09E949B302D6__INCLUDED_

#define NB_FILTER   50

struct _profile_info
{
   BOOL    filter[NB_FILTER];
   BOOL    allcheck;
   int     item_selected;
   CList<long,long&> filled;

   _profile_info()
   {
     memset(filter,0,sizeof(BOOL)*50);
     allcheck = 0;
     item_selected = -1;
   }
   void operator=(_profile_info& other)
   {
     memcpy(filter,other.filter,sizeof(BOOL)*50);
     item_selected = other.item_selected;
     filled.RemoveAll();
     for (POSITION pos = other.filled.GetHeadPosition(); pos;)
       filled.AddTail(other.filled.GetNext(pos));
     allcheck = other.allcheck;
   }
};

class CSaveProfile
{
  public:
    CSaveProfile(BOOL bIsUser);
    CSaveProfile();
    ~CSaveProfile();
    CSaveProfile(CSaveProfile& other)
    {
      *this = other;
    }

    void operator=(CSaveProfile& other)
    {
      m_pSave   = other.m_pSave;
      m_bIsUser = other.m_bIsUser;
      m_Profile = other.m_Profile;
    }

    virtual CSave * GetSave();
    void    SetSave(CSave*pSave);
    BOOL    IsUser();
    
    void           SetProfileInfo(_profile_info* pProfile);
    _profile_info* GetProfileInfo();

  protected:
    CSave *         m_pSave;
    BOOL            m_bIsUser;    
    _profile_info   m_Profile;
};


class CSaveProfileList:public CList<CSaveProfile,CSaveProfile&>
{
  public:
    CSaveProfileList() {};

    void RemoveAt(POSITION position);
    void RemoveAll();
    void RemoveTail();
};


#endif