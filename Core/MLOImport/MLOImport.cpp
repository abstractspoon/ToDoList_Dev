// MLOImport.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "MLOImport.h"
#include "MLOImporter.h"
#include "MLOExporter.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////

CMLOImportApp::CMLOImportApp()
{
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CMLOImportApp object

CMLOImportApp theApp;

/////////////////////////////////////////////////////////////////////////////

DLL_DECLSPEC IImportTasklist* CreateImportInterface()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	
	return new CMLOImporter;
}

DLL_DECLSPEC IExportTasklist* CreateExportInterface()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	
	return new CMLOExporter;
}

DLL_DECLSPEC int GetInterfaceVersion()
{
	return IIMPORTEXPORT_VERSION;
}
