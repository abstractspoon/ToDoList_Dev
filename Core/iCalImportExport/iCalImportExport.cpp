// iCalImportExport.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "resource.h"
#include "iCalImportExport.h"
#include "iCalImporter.h"
#include "iCalExporter.h"

#include "..\Shared\WinHelpButton.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__; 
#endif

/////////////////////////////////////////////////////////////////////////////
// CICalImportExportApp construction

CICalImportExportApp::CICalImportExportApp()
{
}

BOOL CICalImportExportApp::InitInstance()
{
	CWinHelpButton::SetDefaultIcon(LoadIcon(IDI_HELP_BUTTON));

	return CWinApp::InitInstance();
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CICalImportExportApp object

CICalImportExportApp theApp;

/////////////////////////////////////////////////////////////////////////////

DLL_DECLSPEC IImportTasklist* CreateImportInterface()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	
	return new CiCalImporter;
}

DLL_DECLSPEC IExportTasklist* CreateExportInterface()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	
	return new CiCalExporter;
}

DLL_DECLSPEC int GetInterfaceVersion()
{
	return IIMPORTEXPORT_VERSION;
}
