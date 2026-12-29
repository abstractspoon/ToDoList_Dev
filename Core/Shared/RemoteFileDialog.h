#if !defined(AFX_REMOTEFILEDIALOG_H__1EB7B1E7_62C6_4402_945E_D60A50455E39__INCLUDED_)
#define AFX_REMOTEFILEDIALOG_H__1EB7B1E7_62C6_4402_945E_D60A50455E39__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////

#include "FileEdit.h"
#include "RuntimeDlg.h"
#include "SizeGrip.h"
#include "EnToolBar.h"

#include <afxinet.h>
#include <afxtempl.h>

/////////////////////////////////////////////////////////////////////////////

enum // flags
{
	RFD_DOWNLOAD		= 0x0000,
	RFD_UPLOAD			= 0x0001,
	RFD_FILEMUSTEXIST	= 0x0002, // implies RFD_DOWNLOAD
	RFD_MULTISELECT		= 0x0004,
	RFD_FOLDERSELECT	= 0x0008, // upload only, excludes files
	RFD_NONAVIGATE		= 0x0010, // use is restricted to initial directory
};

/////////////////////////////////////////////////////////////////////////////

// Return from DoModal
const int IDCHANGESERVER = 10; // IDTRYAGAIN

/////////////////////////////////////////////////////////////////////////////

struct FILERESULT
{
	FILERESULT(LPCTSTR szFilePath = NULL, DWORD size = 0);

	CString sFileName; // sans path
	CString sFilePath; // relative to root
	DWORD dwSize;
};
typedef CArray<FILERESULT, FILERESULT&> CFileResultArray;

/////////////////////////////////////////////////////////////////////////////

class IPreferences;

/////////////////////////////////////////////////////////////////////////////
// CRemoteFileDialog dialog

class CRemoteFileDialog : public CRuntimeDlg
{
// Construction
public:
	CRemoteFileDialog(CFtpConnection* pConnection, 
					  LPCTSTR szServer, 
					  LPCTSTR szFilters = NULL, 
					  LPCTSTR szInitialFolder = NULL, 
					  HICON hIcon = NULL,
					  UINT nHelpID = 0);

	virtual ~CRemoteFileDialog();

	int DoModal(IPreferences* pPrefs, 
				LPCTSTR szKey, 
				DWORD dwOptions = RFD_DOWNLOAD | RFD_FILEMUSTEXIST | RFD_MULTISELECT, 
				LPCTSTR szFilename = NULL,
				LPCTSTR szCaption = NULL);

	BOOL IsRootFolder() { return m_bRoot; }
	CString GetFolder() { return m_bRoot ? _T("") : m_sCurFolder; }
	CString GetFirstPath();

	int GetPathCount() { return m_aFiles.GetSize(); }
	void GetPaths(CFileResultArray& aFiles) { aFiles.Copy(m_aFiles); }

protected:
	CComboBox	m_cbFileTypes;
	CListCtrl	m_lcFiles;
	CString	m_sCurFolder;
	CString	m_sFilenames;
	CString	m_sServer;
	CString m_sFilterExt;
	CFileEdit	m_eCurFolder;
	CFileEdit	m_eFilename;
	CFtpConnection* m_pConnection;
	DWORD m_dwFileSize; // selected file
	CEnToolBar m_toolbar;
	CFileResultArray m_aFiles;
	DWORD m_dwOptions;
	BOOL m_bFilling;
	CSizeGrip m_sbGrip;
	HICON m_hIcon;
	UINT m_nHelpID;

	IPreferences* m_pPrefs;
	CString m_sPrefKey;

	struct FILEFILTER
	{
		FILEFILTER() {}
		FILEFILTER(LPCTSTR szName, LPCTSTR szExt) : sName(szName), sExt(szExt) {}

		CString sName;
		CString sExt;
	};

	CArray<FILEFILTER, FILEFILTER&> m_aFilters;

	// sorting
	struct FILEITEM
	{
		FILEITEM() { nType = 0; dwSize = 0; dLastMod = 0.0; }

		CString sFilename;
		int nType;
		DWORD dwSize;
		COleDateTime dLastMod;
	};

	typedef CArray<FILEITEM, FILEITEM&> CFIArray;
	typedef CMap<int, int, FILEITEM, FILEITEM&> CFileMap;
	CFileMap m_mapItems;
	BOOL m_bRoot;
	BOOL m_bInitReport;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual void OnOK();
	virtual void PostCreate();
	virtual BOOL OnInitDialog();

protected:
	afx_msg void OnSelchangeFiletypes();
	afx_msg void OnChangeFilename();
	afx_msg void OnDblclkFilelist(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnItemchangedFilelist(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnGetMinMaxInfo(MINMAXINFO FAR* lpMMI);
	afx_msg void OnToolbarDropDown(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnViewMenu();
	afx_msg void OnUpOneLevel();
	afx_msg void OnChangeServer();
	afx_msg void OnChangeView(UINT nCmdID);
	afx_msg BOOL OnToolbarNeedText(UINT id, NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg BOOL OnHelpInfo(HELPINFO* lpHelpInfo);

	DECLARE_MESSAGE_MAP()

	void SetCurrentFolder(LPCTSTR szFolder);
	int GetFirstSelectedItem(); // assumes single selection
	int AddFileItem(LPCTSTR szFileName, int nType, UINT nUniqueID, DWORD dwFileSize, 
					const FILETIME* pLastMod = NULL, int nImage = -1);
	int GetItemType(int nItem);
	DWORD GetItemSize(int nItem);
	void InitFilterArray(LPCTSTR szFilters);
	void FillFileList(); // for whereever its at
	int FindMatch(LPCTSTR szFilename);
	BOOL FileMustExist() { return !(m_dwOptions & RFD_UPLOAD) && (m_dwOptions & RFD_FILEMUSTEXIST); }
	BOOL FolderSelect() { return (m_dwOptions & RFD_UPLOAD) && (m_dwOptions & RFD_FOLDERSELECT); }
	void UpdateOKButton(BOOL bRefreshResults = TRUE);
	void UpdateFileResults();
	void SaveWindowPos();

	static CString FormatSize(DWORD dwSize);
	static CString FormatDate(double dDate);
	static int CALLBACK SortProc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
};

#endif // !defined(AFX_REMOTEFILEDIALOG_H__1EB7B1E7_62C6_4402_945E_D60A50455E39__INCLUDED_)
