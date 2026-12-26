// TaskFileTest.cpp: implementation of the CTaskFileTest class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "TDLTest.h"
#include "ToDoCtrlTaskLinkTest.h"

#include "..\ToDoList\ToDoCtrl.h"
#include "..\ToDoList\TDCContentMgr.h"

#include "..\Shared\ShortcutManager.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////

// Stubs
CTDCContentMgr mgrContent;
CShortcutManager mgrShortcuts;
CONTENTFORMAT cfDefault;
TDCCOLEDITFILTERVISIBILITY visDefault;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CToDoCtrlTaskLinkTest::CToDoCtrlTaskLinkTest(const CTestUtils& utils) 
	: 
	CTDLTestBase(_T("CToDoCtrlTaskLinkTest"), utils),
	m_tdc(mgrContent, mgrShortcuts, cfDefault, visDefault)
{

}

CToDoCtrlTaskLinkTest::~CToDoCtrlTaskLinkTest()
{

}

TESTRESULT CToDoCtrlTaskLinkTest::Run()
{
	ClearTotals();

	TestFormatTaskLink();
	TestFormatTaskDependency();
	TestParseTaskLink();
	TestParseTaskDependency();

	return GetTotals();
}

void CToDoCtrlTaskLinkTest::TestFormatTaskLink()
{
	CTDCScopedTest test(*this, _T("CToDoCtrl::FormatTaskLink"));

	//  ---------------------------------------
	// Local task link

	ExpectEQ(m_tdc.FormatTaskLink(10, FALSE), _T("tdl://10"));

#ifndef _DEBUG
	// These assert so we only run them in release
	ExpectEQ(m_tdc.FormatTaskLink(0, FALSE), _T("")); // Must provide task ID
	ExpectEQ(m_tdc.FormatTaskLink(0, TRUE), _T("")); // Must provide task ID
#endif

	//  ---------------------------------------
	// Local file path

	m_tdc.SetFilePath(_T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

	ExpectEQ(m_tdc.FormatTaskLink(11, TRUE), _T("tdl://C:/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?11"));

	//  ---------------------------------------
	// UNC file path

	m_tdc.SetFilePath(_T("\\\\Server\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

#ifndef _DEBUG
	// These assert so we only run them in release
	ExpectEQ(m_tdc.FormatTaskLink(0, FALSE), _T("")); // Must provide task ID
	ExpectEQ(m_tdc.FormatTaskLink(0, TRUE), _T("")); // Must provide task ID
#endif

	ExpectEQ(m_tdc.FormatTaskLink(13, TRUE), _T("tdl:////Server/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?13"));

	//  ---------------------------------------
	// Empty file path

	m_tdc.SetFilePath(_T(""));

#ifndef _DEBUG
	// These assert so we only run them in release
	ExpectEQ(m_tdc.FormatTaskLink(10, TRUE), _T("")); // Must have been saved for 'full' task link
#endif
}

void CToDoCtrlTaskLinkTest::TestFormatTaskDependency()
{
	CTDCScopedTest test(*this, _T("CToDoCtrl::FormatTaskDependency"));

	//  ----------------------------------------
	// Local dependency

	ExpectEQ(m_tdc.FormatTaskDependency(11, FALSE), _T("11"));

#ifndef _DEBUG
	// These assert so we only run them in release
	ExpectEQ(m_tdc.FormatTaskDependency(0, FALSE), _T("")); // Must provide task ID
	ExpectEQ(m_tdc.FormatTaskDependency(0, TRUE), _T("")); // Must provide task ID
#endif

	//  ---------------------------------------
	// Local file path

	m_tdc.SetFilePath(_T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

	ExpectEQ(m_tdc.FormatTaskDependency(11, TRUE), _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl?11"));
	
	//  ---------------------------------------
	// UNC file path

	m_tdc.SetFilePath(_T("\\\\Server\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

	ExpectEQ(m_tdc.FormatTaskDependency(13, TRUE), _T("\\\\Server\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl?13"));

	//  ---------------------------------------
	// Empty file path

	m_tdc.SetFilePath(_T(""));

#ifndef _DEBUG
	ExpectEQ(m_tdc.FormatTaskDependency(10, TRUE), _T("")); // Must have been saved for 'full' task link
#endif
}

void CToDoCtrlTaskLinkTest::TestParseTaskLink()
{
	CTDCScopedTest test(*this, _T("CToDoCtrl::ParseTaskLink"));

	// Task links (bURL = TRUE)

	// Note: Handles ONLY URLs
	// Note: Windows 10/11 adds a third forward slash to the protocol
	// Note: Chrome removes the colon after the drive letter

	// For relative task links
	m_tdc.SetFilePath(_T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

	DWORD dwTaskID = 0;
	CString sFilePath;

	// Protocol only
	{
		ExpectFalse(m_tdc.ParseTaskLink(_T("tdl://"), TRUE, dwTaskID, sFilePath));
		ExpectFalse(m_tdc.ParseTaskLink(_T("tdl:///"), TRUE, dwTaskID, sFilePath));
	}

	// Task ID only
	{
		ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://10"), TRUE, dwTaskID, sFilePath));
		ExpectEQ(dwTaskID, 10UL);
		ExpectEQ(sFilePath, _T(""));

		ExpectTrue(m_tdc.ParseTaskLink(_T("tdl:///11"), TRUE, dwTaskID, sFilePath));
		ExpectEQ(dwTaskID, 11UL);
		ExpectEQ(sFilePath, _T(""));
	}

	// Full paths
	{
		// local paths
		{
			// With Task ID
			{
				// With drive colon
				{
					ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://C:/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?10"), TRUE, dwTaskID, sFilePath));
					ExpectEQ(dwTaskID, 10UL);
					ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

					// Triple forward slash
					ExpectTrue(m_tdc.ParseTaskLink(_T("tdl:///C/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?10"), TRUE, dwTaskID, sFilePath));
					ExpectEQ(dwTaskID, 10UL);
					ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));
				}

				// Without drive colon
				{
					ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://C/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?10"), TRUE, dwTaskID, sFilePath));
					ExpectEQ(dwTaskID, 10UL);
					ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

					// Triple forward slash
					ExpectTrue(m_tdc.ParseTaskLink(_T("tdl:///C/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?10"), TRUE, dwTaskID, sFilePath));
					ExpectEQ(dwTaskID, 10UL);
					ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));
				}
			}

			// Without Task ID
			{
				// With drive colon
				{
					ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://C:/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl"), TRUE, dwTaskID, sFilePath));
					ExpectEQ(dwTaskID, 0UL);
					ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

					// Triple forward slash
					ExpectTrue(m_tdc.ParseTaskLink(_T("tdl:///C/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl"), TRUE, dwTaskID, sFilePath));
					ExpectEQ(dwTaskID, 0UL);
					ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));
				}

				// Without drive colon
				{
					ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://C/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl"), TRUE, dwTaskID, sFilePath));
					ExpectEQ(dwTaskID, 0UL);
					ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

					// Triple forward slash
					ExpectTrue(m_tdc.ParseTaskLink(_T("tdl:///C/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl"), TRUE, dwTaskID, sFilePath));
					ExpectEQ(dwTaskID, 0UL);
					ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));
				}
			}
		}

		// UNC paths
		{
			// With Task ID
			{
				ExpectTrue(m_tdc.ParseTaskLink(_T("tdl:////Server/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?10"), TRUE, dwTaskID, sFilePath));
				ExpectEQ(dwTaskID, 10UL);
				ExpectEQ(sFilePath, _T("\\\\Server\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

				// Triple forward slash
				ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://///Server/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?10"), TRUE, dwTaskID, sFilePath));
				ExpectEQ(dwTaskID, 10UL);
				ExpectEQ(sFilePath, _T("\\\\Server\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));
			}

			// Without Task ID
			{
				ExpectTrue(m_tdc.ParseTaskLink(_T("tdl:////Server/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl"), TRUE, dwTaskID, sFilePath));
				ExpectEQ(dwTaskID, 0UL);
				ExpectEQ(sFilePath, _T("\\\\Server\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

				// Triple forward slash
				ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://///Server/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl"), TRUE, dwTaskID, sFilePath));
				ExpectEQ(dwTaskID, 0UL);
				ExpectEQ(sFilePath, _T("\\\\Server\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));
			}
		}
	}

	// Relative paths
	{
		// Task ID and path
		ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://A%20Tasklist.tdl?10"), TRUE, dwTaskID, sFilePath));
		ExpectEQ(dwTaskID, 10UL);
		ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

		// Path only
		ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://A%20Tasklist.tdl"), TRUE, dwTaskID, sFilePath));
		ExpectEQ(dwTaskID, 0UL);
		ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));
	}

	// Misc
	{
		// Missing taskID is okay
		ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://C:/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?"), TRUE, dwTaskID, sFilePath));
		ExpectEQ(dwTaskID, 0UL);
		ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

		// Non-numeric taskID is NOT okay
		ExpectFalse(m_tdc.ParseTaskLink(_T("tdl://C:/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?20B"), TRUE, dwTaskID, sFilePath));
		ExpectEQ(dwTaskID, 0UL);
		ExpectEmpty(sFilePath);

		// Missing tdl:// is NOT okay
		ExpectFalse(m_tdc.ParseTaskLink(_T(""), TRUE, dwTaskID, sFilePath));
		ExpectFalse(m_tdc.ParseTaskLink(_T("10"), TRUE, dwTaskID, sFilePath));
		ExpectFalse(m_tdc.ParseTaskLink(_T("C:/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?10"), TRUE, dwTaskID, sFilePath));
		ExpectFalse(m_tdc.ParseTaskLink(_T("//Server/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?10"), TRUE, dwTaskID, sFilePath));
		ExpectFalse(m_tdc.ParseTaskLink(_T("A%20Tasklist.tdl?10"), TRUE, dwTaskID, sFilePath));
		ExpectFalse(m_tdc.ParseTaskLink(_T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl?10"), TRUE, dwTaskID, sFilePath));
		ExpectFalse(m_tdc.ParseTaskLink(_T("\\\\Server\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl?10"), TRUE, dwTaskID, sFilePath));
		ExpectFalse(m_tdc.ParseTaskLink(_T("A Tasklist.tdl?10"), TRUE, dwTaskID, sFilePath));
	}
}

void CToDoCtrlTaskLinkTest::TestParseTaskDependency()
{
	CTDCScopedTest test(*this, _T("CToDoCtrl::ParseDependency"));
	
	// Task Dependencies (bURL = FALSE)

	// Note: Handles both URLs and non_URLs
	// Note: Issues with tripple forward slashes and missing colons
	//       tested in TestParseTaskLink

	// For relative dependencies
	m_tdc.SetFilePath(_T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

	DWORD dwTaskID = 0;
	CString sFilePath;

	// Task ID only
	{
		ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://10"), FALSE, dwTaskID, sFilePath));
		ExpectEQ(dwTaskID, 10UL);
		ExpectEQ(sFilePath, _T(""));

		ExpectTrue(m_tdc.ParseTaskLink(_T("10"), FALSE, dwTaskID, sFilePath));
		ExpectEQ(dwTaskID, 10UL);
		ExpectEQ(sFilePath, _T(""));
	}

	// Full paths
	{
		// local paths
		{
			// With Task ID
			{
				ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://C:/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?10"), FALSE, dwTaskID, sFilePath));
				ExpectEQ(dwTaskID, 10UL);
				ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

				ExpectTrue(m_tdc.ParseTaskLink(_T("C:/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?10"), FALSE, dwTaskID, sFilePath));
				ExpectEQ(dwTaskID, 10UL);
				ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));
			}

			// Without Task ID
			{
				ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://C:/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl"), FALSE, dwTaskID, sFilePath));
				ExpectEQ(dwTaskID, 0UL);
				ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

				ExpectTrue(m_tdc.ParseTaskLink(_T("C:/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl"), FALSE, dwTaskID, sFilePath));
				ExpectEQ(dwTaskID, 0UL);
				ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

				ExpectTrue(m_tdc.ParseTaskLink(_T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"), FALSE, dwTaskID, sFilePath));
				ExpectEQ(dwTaskID, 0UL);
				ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));
			}
		}

		// UNC paths
		{
			// With Task ID
			{
				ExpectTrue(m_tdc.ParseTaskLink(_T("tdl:////Server/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?10"), FALSE, dwTaskID, sFilePath));
				ExpectEQ(dwTaskID, 10UL);
				ExpectEQ(sFilePath, _T("\\\\Server\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

				ExpectTrue(m_tdc.ParseTaskLink(_T("//Server/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?10"), FALSE, dwTaskID, sFilePath));
				ExpectEQ(dwTaskID, 10UL);
				ExpectEQ(sFilePath, _T("\\\\Server\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));
			}

			// Without Task ID
			{
				ExpectTrue(m_tdc.ParseTaskLink(_T("tdl:////Server/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl"), FALSE, dwTaskID, sFilePath));
				ExpectEQ(dwTaskID, 0UL);
				ExpectEQ(sFilePath, _T("\\\\Server\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

				ExpectTrue(m_tdc.ParseTaskLink(_T("//Server/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl"), FALSE, dwTaskID, sFilePath));
				ExpectEQ(dwTaskID, 0UL);
				ExpectEQ(sFilePath, _T("\\\\Server\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

				ExpectTrue(m_tdc.ParseTaskLink(_T("\\\\Server\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"), FALSE, dwTaskID, sFilePath));
				ExpectEQ(dwTaskID, 0UL);
				ExpectEQ(sFilePath, _T("\\\\Server\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));
			}
		}
	}

	// Relative paths only
	{
		// with Task ID
		{
			ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://A%20Tasklist.tdl?10"), FALSE, dwTaskID, sFilePath));
			ExpectEQ(dwTaskID, 10UL);
			ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

			ExpectTrue(m_tdc.ParseTaskLink(_T("A%20Tasklist.tdl?10"), FALSE, dwTaskID, sFilePath));
			ExpectEQ(dwTaskID, 10UL);
			ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));
		}

		// without Task ID
		{
			ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://A%20Tasklist.tdl"), FALSE, dwTaskID, sFilePath));
			ExpectEQ(dwTaskID, 0UL);
			ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

			ExpectTrue(m_tdc.ParseTaskLink(_T("A%20Tasklist.tdl"), FALSE, dwTaskID, sFilePath));
			ExpectEQ(dwTaskID, 0UL);
			ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

			ExpectTrue(m_tdc.ParseTaskLink(_T("A Tasklist.tdl"), FALSE, dwTaskID, sFilePath));
			ExpectEQ(dwTaskID, 0UL);
			ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));
		}
	}

	// Missing taskID is okay
	{
		ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://C:/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?"), FALSE, dwTaskID, sFilePath));
		ExpectEQ(dwTaskID, 0UL);
		ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

		ExpectTrue(m_tdc.ParseTaskLink(_T("C:/Users/Daniel%20Godson/AppData/Local/A%20Tasklist.tdl?"), FALSE, dwTaskID, sFilePath));
		ExpectEQ(dwTaskID, 0UL);
		ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

		ExpectTrue(m_tdc.ParseTaskLink(_T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl?"), FALSE, dwTaskID, sFilePath));
		ExpectEQ(dwTaskID, 0UL);
		ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

		ExpectTrue(m_tdc.ParseTaskLink(_T("tdl://A%20Tasklist.tdl?"), FALSE, dwTaskID, sFilePath));
		ExpectEQ(dwTaskID, 0UL);
		ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

		ExpectTrue(m_tdc.ParseTaskLink(_T("A%20Tasklist.tdl?"), FALSE, dwTaskID, sFilePath));
		ExpectEQ(dwTaskID, 0UL);
		ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));

		ExpectTrue(m_tdc.ParseTaskLink(_T("A Tasklist.tdl?"), FALSE, dwTaskID, sFilePath));
		ExpectEQ(dwTaskID, 0UL);
		ExpectEQ(sFilePath, _T("C:\\Users\\Daniel Godson\\AppData\\Local\\A Tasklist.tdl"));
	}
}
