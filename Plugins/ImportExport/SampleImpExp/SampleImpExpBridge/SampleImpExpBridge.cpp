// ExporterBridge.cpp : Defines the exported functions for the DLL application.
//

#include "stdafx.h"
#include "SampleImpExpBridge.h"

#include <unknwn.h>
#include <tchar.h>

#include <Interfaces\ITasklist.h>
#include <Interfaces\ITransText.h>
#include <Interfaces\IPreferences.h>

////////////////////////////////////////////////////////////////////////////////////////////////

#using <PluginHelpers.dll> as_friend

////////////////////////////////////////////////////////////////////////////////////////////////

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Runtime::InteropServices;

using namespace SampleImpExp;

using namespace Abstractspoon::Tdl::PluginHelpers;

////////////////////////////////////////////////////////////////////////////////////////////////

// This is the constructor of a class that has been exported.
// see ExporterBridge.h for the class definition
CSampleImpExpBridge::CSampleImpExpBridge()
{
	//m_hIcon = Win32::LoadHIcon(L"SampleImpExpBridge.dll", IDI_SAMPLE, 16, true);
}

void CSampleImpExpBridge::Release()
{
	delete this;
}

void CSampleImpExpBridge::SetLocalizer(ITransText* pTT)
{
	if (m_pTT == nullptr)
		m_pTT = pTT;
}

HICON CSampleImpExpBridge::GetIcon() const
{
	return m_hIcon;
}

LPCWSTR CSampleImpExpBridge::GetMenuText() const
{
	return L"Sample";
}

LPCWSTR CSampleImpExpBridge::GetFileFilter() const
{
	return L"smp";
}

LPCWSTR CSampleImpExpBridge::GetFileExtension() const
{
	return L"smp";
}

LPCWSTR CSampleImpExpBridge::GetTypeID() const
{
	return L"F0D68A9A-EEA3-4D2A-9242-86CF893CE8B0";
}

////////////////////////////////////////////////////////////////////////////////////////////////

IIMPORTEXPORT_RESULT CSampleImpExpBridge::Export(const ITaskList* pSrcTaskFile, LPCWSTR szDestFilePath, DWORD dwFlags, IPreferences* pPrefs, LPCWSTR szKey, HWND hwndNotify)
{
	// call into out sibling C# module to do the actual work
	auto prefs = gcnew Preferences(pPrefs);
	auto key = gcnew String(szKey);
	auto srcTasks = gcnew TaskList(pSrcTaskFile);
	auto trans = gcnew Translator(m_pTT);
	auto destPath = gcnew String(szDestFilePath);

	auto exporter = gcnew SampleImpExpCore(trans);
	
	// do the export
	bool bSilent = ((dwFlags & IIEF_SILENT) != 0);

	if (exporter->Export(srcTasks, destPath, bSilent, prefs, key))
		return IIER_SUCCESS;

	// else
	return IIER_OTHER;
}

IIMPORTEXPORT_RESULT CSampleImpExpBridge::Export(const IMultiTaskList* pSrcTaskFile, LPCWSTR szDestFilePath, DWORD dwFlags, IPreferences* pPrefs, LPCWSTR szKey, HWND hwndNotify)
{
	// TODO
	return IIER_OTHER;
}
