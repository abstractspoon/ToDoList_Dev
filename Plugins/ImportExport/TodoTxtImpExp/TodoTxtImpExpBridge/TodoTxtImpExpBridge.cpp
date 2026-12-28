// ExporterBridge.cpp : Defines the exported functions for the DLL application.
//

#include "stdafx.h"
#include "TodoTxtImpExpBridge.h"
#include "resource.h"

#include <unknwn.h>
#include <tchar.h>
#include <msclr\auto_gcroot.h>

#include <Interfaces\ITasklist.h>
#include <Interfaces\ITransText.h>
#include <Interfaces\IPreferences.h>

////////////////////////////////////////////////////////////////////////////////////////////////

#using <PluginHelpers.dll> as_friend

////////////////////////////////////////////////////////////////////////////////////////////////

using namespace TodoTxtImpExp;
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Runtime::InteropServices;

using namespace Abstractspoon::Tdl::PluginHelpers;

////////////////////////////////////////////////////////////////////////////////////////////////

const LPCWSTR TODOTXTEXPORTER_GUID = L"B18C3861-08F5-4B5B-B1E3-8D17012AE17E";
const LPCWSTR TODOTXTIMPORTER_GUID = L"E18EBEBB-4F06-476B-B3C9-069A6B25D521";

const LPCWSTR TODOTXTIMPEXP_MENUTXT = L"todo.txt";
const LPCWSTR TODOTXTIMPEXP_FILTER = L"todo.txt Files (*.txt)|*.txt||";
const LPCWSTR TODOTXTIMPEXP_FILEEXT = L"txt";

////////////////////////////////////////////////////////////////////////////////////////////////

CTodoTxtExporterBridge::CTodoTxtExporterBridge()
	:
	m_hIcon(NULL),
	m_pTT(nullptr)
{
	m_hIcon = Win32::LoadHIcon(L"TodoTxtImpExpBridge.dll", IDI_TODOTXT, 16, true);
}

void CTodoTxtExporterBridge::SetLocalizer(ITransText* pTT)
{
	if (m_pTT == nullptr)
		m_pTT = pTT;
}

HICON CTodoTxtExporterBridge::GetIcon() const
{
	return m_hIcon;
}

LPCWSTR CTodoTxtExporterBridge::GetMenuText() const
{
	return TODOTXTIMPEXP_MENUTXT;
}

LPCWSTR CTodoTxtExporterBridge::GetFileFilter() const
{
	return TODOTXTIMPEXP_FILTER;
}

LPCWSTR CTodoTxtExporterBridge::GetFileExtension() const
{
	return TODOTXTIMPEXP_FILEEXT;
}

LPCWSTR CTodoTxtExporterBridge::GetTypeID() const
{
	return TODOTXTEXPORTER_GUID;
}

void CTodoTxtExporterBridge::Release()
{
	delete this;
}

// IExportTasklist
IIMPORTEXPORT_RESULT CTodoTxtExporterBridge::Export(const ITaskList* pSrcTaskFile, LPCWSTR szDestFilePath, DWORD dwFlags, IPreferences* pPrefs, LPCWSTR szKey, HWND hwndNotify)
{
	auto prefs = gcnew Preferences(pPrefs);
	auto key = gcnew String(szKey);
	auto srcTasks = gcnew TaskList(pSrcTaskFile);
	auto trans = gcnew Translator(m_pTT);
	auto typeID = gcnew String(GetTypeID());
	auto destPath = gcnew String(szDestFilePath);
	auto notify = static_cast<IntPtr>(hwndNotify);
	bool silent = ((dwFlags & IIEF_SILENT) != 0);

	// do the export
	auto exporter = gcnew TodoTxtExporter(typeID, trans, notify);
	
	if (exporter->Export(srcTasks, destPath, silent, prefs, key))
	{
		return IIER_SUCCESS;
	}

	// else
	return IIER_OTHER;
}

IIMPORTEXPORT_RESULT CTodoTxtExporterBridge::Export(const IMultiTaskList* pSrcTaskFile, LPCWSTR szDestFilePath, DWORD dwFlags, IPreferences* pPrefs, LPCWSTR szKey, HWND hwndNotify)
{
	// TODO
	return IIER_OTHER;
}

////////////////////////////////////////////////////////////////////////////////////////////////

CTodoTxtImporterBridge::CTodoTxtImporterBridge()
	:
	m_hIcon(NULL),
	m_pTT(nullptr)
{
	m_hIcon = Win32::LoadHIcon(L"TodoTxtImpExpBridge.dll", IDI_TODOTXT, 16, true);
}

void CTodoTxtImporterBridge::SetLocalizer(ITransText* pTT)
{
	if (m_pTT == nullptr)
		m_pTT = pTT;
}

HICON CTodoTxtImporterBridge::GetIcon() const
{
	return m_hIcon;
}

LPCWSTR CTodoTxtImporterBridge::GetMenuText() const
{
	return TODOTXTIMPEXP_MENUTXT;
}

LPCWSTR CTodoTxtImporterBridge::GetFileFilter() const
{
	return TODOTXTIMPEXP_FILTER;
}

LPCWSTR CTodoTxtImporterBridge::GetFileExtension() const
{
	return TODOTXTIMPEXP_FILEEXT;
}

LPCWSTR CTodoTxtImporterBridge::GetTypeID() const
{
	return TODOTXTIMPORTER_GUID;
}

void CTodoTxtImporterBridge::Release()
{
	delete this;
}

// IImportTasklist
IIMPORTEXPORT_RESULT CTodoTxtImporterBridge::Import(LPCWSTR szSrcFilePath, ITaskList* pDestTaskFile, DWORD dwFlags, IPreferences* pPrefs, LPCWSTR szKey, HWND hwndNotify)
{
	auto prefs = gcnew Preferences(pPrefs);
	auto key = gcnew String(szKey);
	auto destTasks = gcnew TaskList(pDestTaskFile);
	auto trans = gcnew Translator(m_pTT);
	auto typeID = gcnew String(GetTypeID());
	auto srcPath = gcnew String(szSrcFilePath);
	auto notify = static_cast<IntPtr>(hwndNotify);
	bool silent = ((dwFlags & IIEF_SILENT) != 0);

	// do the import
	auto importer = gcnew TodoTxtImporter(typeID, trans, notify);

	if (importer->Import(srcPath, destTasks, silent, prefs, key))
	{
		return IIER_SUCCESS;
	}

	// else
	return IIER_OTHER;
}
