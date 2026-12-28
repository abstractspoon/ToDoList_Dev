#pragma once

/////////////////////////////////////////////////////////////////////////////

#include <Interfaces\IImportExport.h>

/////////////////////////////////////////////////////////////////////////////

class CTodoTxtImporterBridge : public IImportTasklist
{
public:
	CTodoTxtImporterBridge();

public:
	void SetLocalizer(ITransText* pTT);
	HICON GetIcon() const;
	bool SupportsHtmlComments() const { return false; }

	LPCWSTR GetMenuText() const;
	LPCWSTR GetFileFilter() const;
	LPCWSTR GetFileExtension() const;
	LPCWSTR GetTypeID() const;

	void Release();

	IIMPORTEXPORT_RESULT Import(LPCWSTR szSrcFilePath, ITaskList* pDestTaskFile, DWORD dwFlags, IPreferences* pPrefs, LPCWSTR szKey, HWND hwndNotify);

protected:
	HICON m_hIcon;
	ITransText* m_pTT;
};

/////////////////////////////////////////////////////////////////////////////

class CTodoTxtExporterBridge : public IExportTasklist
{
public:
	CTodoTxtExporterBridge();

	void SetLocalizer(ITransText* pTT);
	HICON GetIcon() const;
	bool SupportsHtmlComments() const { return false; }

	LPCWSTR GetMenuText() const;
	LPCWSTR GetFileFilter() const;
	LPCWSTR GetFileExtension() const;
	LPCWSTR GetTypeID() const;

	void Release();

	IIMPORTEXPORT_RESULT Export(const ITaskList* pSrcTaskFile, LPCWSTR szDestFilePath, DWORD dwFlags, IPreferences* pPrefs, LPCWSTR szKey, HWND hwndNotify);
	IIMPORTEXPORT_RESULT Export(const IMultiTaskList* pSrcTaskFile, LPCWSTR szDestFilePath, DWORD dwFlags, IPreferences* pPrefs, LPCWSTR szKey, HWND hwndNotify);

protected:
	HICON m_hIcon;
	ITransText* m_pTT;
};

/////////////////////////////////////////////////////////////////////////////

DLL_DECLSPEC int GetInterfaceVersion()
{
   return IIMPORTEXPORT_VERSION;
}

DLL_DECLSPEC IExportTasklist* CreateExportInterface()
{
   return new CTodoTxtExporterBridge();
}

DLL_DECLSPEC IImportTasklist* CreateImportInterface()
{
   return new CTodoTxtImporterBridge();
}
