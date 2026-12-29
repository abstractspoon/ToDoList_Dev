#pragma once

///////////////////////////////////////////////////////////////////////

#include <Interfaces\ITasklistStorage.h>

///////////////////////////////////////////////////////////////////////

class CMySqlStorageBridge : public ITasklistStorage
{
public:
	CMySqlStorageBridge();

   void Release(); // releases the interface

   virtual LPCWSTR GetMenuText() const;
   virtual HICON GetIcon() const;
   virtual LPCWSTR GetTypeID() const;

   virtual void SetLocalizer(ITransText* pTT);

   virtual bool RetrieveTasklist(ITS_TASKLISTINFO* pFInfo, ITaskList* pDestTaskFile, IPreferences* pPrefs, LPCWSTR szKey, bool bPrompt, HWND hwndNotify);
   virtual bool StoreTasklist(ITS_TASKLISTINFO* pFInfo, const ITaskList* pSrcTaskFile, IPreferences* pPrefs, LPCWSTR szKey, bool bPrompt, HWND hwndNotify);

protected:
	HICON m_hIcon;
	ITransText* m_pTT;
	WCHAR szCachedPassword[ITS_PASSWORD_LEN + 1]; // for the session only

protected:
	void CopyInfo(MySqlStorage::TasklistConnectionInfo^ fromDef, ITS_TASKLISTINFO* toInfo);
};

///////////////////////////////////////////////////////////////////////

DLL_DECLSPEC int GetInterfaceVersion()
{
   return ITASKLISTSTORAGE_VERSION;
}

DLL_DECLSPEC ITasklistStorage* CreateTasklistStorageInterface()
{
   return new CMySqlStorageBridge();
}

