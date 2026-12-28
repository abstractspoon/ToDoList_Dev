// OutlookImporter.cpp: implementation of the COutlookImporter class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"

#include "TasklistOutlookImporter.h"
#include "TDLOutlookImportItemsDlg.h"

#include "..\shared\Localizer.h"
#include "..\shared\MSOutlookHelper.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CTaskListOutlookImporter::CTaskListOutlookImporter()
{
	m_icon.SetIcon(CMSOutlookHelper::GetOutlookIcon());
}

CTaskListOutlookImporter::~CTaskListOutlookImporter()
{
}

void CTaskListOutlookImporter::SetLocalizer(ITransText* pTT)
{
	CLocalizer::Initialize(pTT);
}

IIMPORTEXPORT_RESULT CTaskListOutlookImporter::Import(LPCTSTR /*szSrcFilePath*/, ITaskList* pDestTaskFile, DWORD dwFlags, IPreferences* pPrefs, LPCTSTR szKey, HWND /*hwndNotify*/)
{
	BOOL bSilent = ((dwFlags & IIEF_SILENT) != 0);

	if (!bSilent)
	{
		CTDLOutlookImportItemsDlg dlg;

		return dlg.ImportTasks(pDestTaskFile, pPrefs, szKey);
	}

	// else
	return IIER_OTHER;
}
