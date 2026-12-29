// FtpTasklistStorage.cpp: implementation of the CFtpTasklistStorage class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "FtpTasklistStorage.h"

#include "..\Shared\RemoteFile.h"
#include "..\Shared\Misc.h"
#include "..\Shared\FileMisc.h"
#include "..\Shared\EnString.h"
#include "..\Shared\Localizer.h"
#include "..\Shared\ServerDlg.h"
#include "..\Shared\MessageBox.h"
#include "..\Shared\WinHelpButton.h"

#include "..\Interfaces\IHelp.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////

const LPCTSTR FTPSERVER_NAME = _T("Ftp Server");
const LPCTSTR FTPSERVER_GUID = _T("14908CE5_AA9F_4AFC_B72E_3F2BDD0993F0");

/////////////////////////////////////////////////////////////////////////////

// The one and only instance
static CFtpTasklistStorageApp theApp;

//////////////////////////////////////////////////////////////////////

DLL_DECLSPEC ITasklistStorage* CreateTasklistStorageInterface()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	return &theApp;
}

DLL_DECLSPEC int GetInterfaceVersion() 
{ 
	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	return ITASKLISTSTORAGE_VERSION; 
}

//////////////////////////////////////////////////////////////////////
// CKanbanBoardApp

CFtpTasklistStorageApp::CFtpTasklistStorageApp()
{
}

CFtpTasklistStorageApp::~CFtpTasklistStorageApp()
{
}

LPCTSTR CFtpTasklistStorageApp::GetMenuText() const 
{ 
	return FTPSERVER_NAME; 
}

HICON CFtpTasklistStorageApp::GetIcon() const 
{ 
	return m_icon; 
}

LPCTSTR CFtpTasklistStorageApp::GetTypeID() const 
{ 
	return FTPSERVER_GUID; 
}

BOOL CFtpTasklistStorageApp::InitInstance()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	// Set these before anything else
	CWinHelpButton::SetDefaultIcon(LoadIcon(IDI_HELP_BUTTON));

	CMessageBox::SetAppName(GetMenuText());

	m_icon.Load(IDR_FTPSTORAGE);

	return CWinApp::InitInstance();
}

void CFtpTasklistStorageApp::WinHelp(DWORD dwData, UINT /*nCmd*/)
{
	ASSERT(m_pMainWnd && dwData);

	if (m_pMainWnd)
		m_pMainWnd->SendMessage(WM_IH_DOHELP, 0, dwData);
}

bool CFtpTasklistStorageApp::RetrieveTasklist(ITS_TASKLISTINFO* pFInfo, ITaskList* /*pDestTaskFile*/, 
										   IPreferences* pPrefs, LPCTSTR szKey, bool bPrompt, HWND hwndNotify)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	// Set main window handle for the duration of this function only
	m_pMainWnd = CWnd::FromHandle(hwndNotify);

	CString sLocalPath(pFInfo->szLocalFileName);

	if (sLocalPath.IsEmpty())
		sLocalPath = FileMisc::GetTempFolder();

	// split the tasklist ID into it constituent parts
	CRemoteFile rf(FTPSERVER_NAME, (DWORD)FTPSERVER_GUID);
	rf.SetDlgIcon(m_icon);

	CStringArray aIDParts;
	CString sRemotePath;
	
	if (Misc::Split(pFInfo->szTasklistID, aIDParts, _T("::"), TRUE) == 3)
	{
		rf.SetServer(aIDParts[0]);
		sRemotePath = aIDParts[1];
		rf.SetUsername(aIDParts[2]);

		if (Misc::IsEmpty(pFInfo->szPassword))
			rf.SetPassword(m_sCachedPassword);
		else
			rf.SetPassword(pFInfo->szPassword);
	}

	DWORD dwOptions = RMO_CREATEDOWNLOADDIR | RMO_USETEMPFILE | RMO_KEEPFILENAME;
	
	if (bPrompt)
		dwOptions |= RMO_PROMPTFORFILE;

	RMERR nRes = rf.GetFile(sRemotePath, sLocalPath, pPrefs, szKey, dwOptions, CEnString(IDS_TDLFILEFILTER), CEnString(IDS_DOWNLOADDIALOG_TITLE));

	// Revert main window handle
	m_pMainWnd = NULL;

	switch (nRes)
	{
	case RMERR_SUCCESS:
		{
			// Cache password for the session
			m_sCachedPassword = rf.GetPassword();

			// return information to caller 
			CopyInfo(sLocalPath, sRemotePath, rf, pFInfo);
		}
		return true;

	case RMERR_USERCANCELLED:
		break;

	default:
		CMessageBox::AfxShow(IDS_DOWNLOADERROR_TITLE, rf.GetLastError());
		break;
	}

	return false;
}

bool CFtpTasklistStorageApp::StoreTasklist(ITS_TASKLISTINFO* pFInfo, const ITaskList* /*pSrcTaskFile*/, 
										IPreferences* pPrefs, LPCTSTR szKey, bool bPrompt, HWND hwndNotify)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	// Set main window handle for the duration of this function only
	m_pMainWnd = CWnd::FromHandle(hwndNotify);

	CString sLocalPath = pFInfo->szLocalFileName;

	// if not yet saved then save to temp filepath
	if (sLocalPath.IsEmpty())
		sLocalPath = FileMisc::GetTempFilePath(_T("rmf"));

	CRemoteFile rf(FTPSERVER_NAME, (DWORD)FTPSERVER_GUID);
	rf.SetDlgIcon(m_icon);

	DWORD dwOptions = RMO_NOCANCELPROGRESS;

	if (bPrompt)
		dwOptions |= RMO_PROMPTFORFILE;

	// split the tasklist ID into it constituent parts
	CStringArray aIDParts;
	CString sRemotePath;
	
	if (Misc::Split(pFInfo->szTasklistID, aIDParts, _T("::"), TRUE) == 3)
	{
		rf.SetServer(aIDParts[0]);
		sRemotePath = aIDParts[1];
		rf.SetUsername(aIDParts[2]);

		if (Misc::IsEmpty(pFInfo->szPassword))
			rf.SetPassword(m_sCachedPassword);
		else
			rf.SetPassword(pFInfo->szPassword);
	}
	else if (!Misc::IsEmpty(pFInfo->szTasklistName))
	{
		sRemotePath = pFInfo->szTasklistName;
	}
	else
	{
		sRemotePath = FileMisc::GetFileNameFromPath(pFInfo->szLocalFileName);
	}

	RMERR nRes = rf.SetFile(sLocalPath, sRemotePath, pPrefs, szKey, dwOptions, CEnString(IDS_TDLFILEFILTER), CEnString(IDS_UPLOADDIALOG_TITLE));

	// Revert main window handle
	m_pMainWnd = NULL;

	switch (nRes)
	{
	case RMERR_SUCCESS:
		{
			// Cache password for the session
			m_sCachedPassword = rf.GetPassword();

			// return information to caller 
			CopyInfo(sLocalPath, sRemotePath, rf, pFInfo);
		}
		return true;

	case RMERR_USERCANCELLED:
		break;

	default:
		CMessageBox::AfxShow(IDS_UPLOADERROR_TITLE, rf.GetLastError());
		break;
	}

	return false;
}

void CFtpTasklistStorageApp::CopyInfo(const CString& sLocalPath, const CString& sRemotePath, const CRemoteFile& rmFrom, ITS_TASKLISTINFO* pToFInfo)
{
	lstrcpyn(pToFInfo->szLocalFileName, sLocalPath, _MAX_PATH);
	lstrcpyn(pToFInfo->szPassword, rmFrom.GetPassword(), ITS_PASSWORD_LEN);
	lstrcpyn(pToFInfo->szTasklistName, FileMisc::GetFileNameFromPath(sRemotePath, FALSE), _MAX_PATH);

	CString sDisplayPath = rmFrom.FormatRemotePath(sRemotePath);
	lstrcpyn(pToFInfo->szDisplayPath, sDisplayPath, _MAX_PATH);

	CString sTasklistID = rmFrom.GetServer() + _T("::") + sRemotePath + _T("::") + rmFrom.GetUsername();
	lstrcpyn(pToFInfo->szTasklistID, sTasklistID, ITS_TASKLISTID_LEN);
}

void CFtpTasklistStorageApp::SetLocalizer(ITransText* pTT)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	if (CLocalizer::Initialize(pTT))
		CServerDlg::SetItemText(SD_TITLE, IDS_SD_TITLE);
}

void CFtpTasklistStorageApp::Release()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	// Statically allocated -> do nothing
}
