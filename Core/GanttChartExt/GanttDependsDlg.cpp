// GanttCreateDependsDlg.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "GanttMsg.h"
#include "GanttDependsDlg.h"

#include "..\shared\enstring.h"
#include "..\shared\misc.h"
#include "..\shared\localizer.h"
#include "..\shared\HookMgr.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Private class

class CDependsDlgHookMgr : protected CHookMgr<CDependsDlgHookMgr>
{
	friend class CHookMgr<CDependsDlgHookMgr>;

public:
	static BOOL Initialise(IGanttDependencyEditor* pCallback)
	{
		if (!pCallback)
		{
			ASSERT(0);
			return FALSE;
		}

		if (!Instance().InitHooks(HM_KEYBOARD))
			return FALSE;

		Instance().m_pCallback = pCallback;
		return TRUE;
	}

	static void Release()
	{
		GetInstance().ReleaseHooks();
		GetInstance().m_pCallback = NULL;
	}

protected:
	IGanttDependencyEditor* m_pCallback;

protected:
	CDependsDlgHookMgr() : m_pCallback(NULL) {}

	static CDependsDlgHookMgr& Instance() { return CHookMgr<CDependsDlgHookMgr>::GetInstance(); }

	BOOL OnKeyboard(UINT uVirtKey, UINT /*uFlags*/)
	{
		if (uVirtKey == VK_ESCAPE)
			m_pCallback->Cancel();

		return FALSE;
	}
};

/////////////////////////////////////////////////////////////////////////////
// CGanttDependsDlg dialog

CGanttDependsDlg::CGanttDependsDlg(CWnd* pParent)
	: 
	CDialog(IDD_DEPENDS_DIALOG, pParent),
	m_dwFromTaskID(0),
	m_dwNewToTaskID(0),
	m_nStage(GCDDS_PICKINGCANCELLED),
	m_nMode(GCDDM_NONE),
	m_icon(IDR_GANTTCHART),
	m_btnHelp(0, FALSE)
{
	m_sCurStage = _T("");
}


void CGanttDependsDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Text(pDX, IDC_CURRENTSTAGE, m_sCurStage);
}


BEGIN_MESSAGE_MAP(CGanttDependsDlg, CDialog)
	ON_WM_DESTROY()
	ON_WM_HELPINFO()
	ON_CONTROL(BN_CLICKED, IDHELP, OnHelpBtnClick)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////

BOOL CGanttDependsDlg::Create(GCDD_MODE nMode, CWnd* pParent)
{
	// For DoDataExchange
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	
	// sanity check
	ASSERT(pParent);
	ASSERT((nMode == GCDDM_ADD) || 
			(nMode == GCDDM_EDIT) || 
			(nMode == GCDDM_DELETE));

	// set mode here so we can handle it in WM_INITDIALOG
	m_nMode = nMode;

	if (CDialog::Create(IDD_DEPENDS_DIALOG, pParent))
	{
		m_pParentWnd = pParent;
		return TRUE;
	}

	// else
	m_nStage = GCDDS_PICKINGCANCELLED;
	m_nMode = GCDDM_NONE;

	return FALSE;
}

BOOL CGanttDependsDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	CLocalizer::EnableTranslation(*GetDlgItem(IDC_CURRENTSTAGE), FALSE);

	VERIFY(m_btnHelp.Create(IDHELP, this));
		
	// reset state
	m_dwFromTaskID = m_dwCurToTaskID = m_dwNewToTaskID = 0;

	// set initial stage and dialog title
	CEnString sTitle;

	switch (m_nMode)
	{
	case GCDDM_ADD:
		m_nStage = GCDDS_PICKINGFROMTASK;
		sTitle.LoadString(IDS_CREATEDEPEND_TITLE);
		break;

	case GCDDM_EDIT:
		m_nStage = GCDDS_PICKINGFROMDEPEND;
		sTitle.LoadString(IDS_EDITDEPEND_TITLE);
		break;
		
	case GCDDM_DELETE:
		m_nStage = GCDDS_PICKINGFROMDEPEND;
		sTitle.LoadString(IDS_DELETEDEPEND_TITLE);
		break;
		
	default:
		ASSERT(0);
	}

	SetWindowText(sTitle);
	SetIcon(m_icon, FALSE);
	UpdatePrompt();

	CDependsDlgHookMgr::Initialise(this);

	return TRUE;
}

GCDD_MODE CGanttDependsDlg::GetMode() const
{ 
	if (GetSafeHwnd())
		return m_nMode;
	
	// else
	return GCDDM_NONE;
}

void CGanttDependsDlg::OnDestroy() 
{
	CDependsDlgHookMgr::Release();

	if (!IsPickingCompleted())
		Cancel(FALSE);

	if (m_pParentWnd)
		m_pParentWnd->SendMessage(WM_GANTTDEPENDDLG_CLOSE, m_nMode, (LPARAM)GetSafeHwnd());

	m_nMode = GCDDM_NONE;
	
	CDialog::OnDestroy();
}

void CGanttDependsDlg::OnCancel()
{
	Cancel(TRUE);
}

// external
void CGanttDependsDlg::Cancel()
{
	Cancel(TRUE);
}

// internal
void CGanttDependsDlg::Cancel(BOOL bDestroyWindow)
{
	// so that DestroyWindow() will work
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	
	m_nStage = GCDDS_PICKINGCANCELLED;
	m_nMode = GCDDM_NONE;
	
	if (GetSafeHwnd() && bDestroyWindow)
		DestroyWindow();
}

BOOL CGanttDependsDlg::SetFromTask(DWORD dwFromTaskID)
{
	ASSERT(IsPickingFromTask());

	if (!IsPickingFromTask())
		return FALSE;

	m_dwFromTaskID = dwFromTaskID;
	m_dwCurToTaskID = 0;
	
	// set next stage
	m_nStage = GCDDS_PICKINGTOTASK;
	UpdatePrompt();

	return TRUE;
}

BOOL CGanttDependsDlg::SetFromDependency(DWORD dwFromTaskID, DWORD dwCurToTaskID)
{
	// so that DestroyWindow() will work
	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	// sanity checks
	if (!IsPickingFromDependency() || !dwFromTaskID || !dwCurToTaskID)
	{
		ASSERT(0);
		return FALSE;
	}
	
	m_dwFromTaskID = dwFromTaskID;
	m_dwCurToTaskID = dwCurToTaskID;
	
	// set next stage
	switch (m_nMode)
	{
	case GCDDM_EDIT:
		m_nStage = GCDDS_PICKINGTOTASK;
		UpdatePrompt();
		break;
		
	case GCDDM_DELETE:
		m_nStage = GCDDS_PICKINGCOMPLETED;

		// We're done
		DestroyWindow();
		break;
		
	case GCDDM_ADD:
	default:
		ASSERT(0);
		break;
	}

	return TRUE;
}

BOOL CGanttDependsDlg::SetToTask(DWORD dwToTaskID)
{
	// so that DestroyWindow() will work
	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	ASSERT(IsPickingToTask());
	
	if (!IsPickingToTask())
		return FALSE;

	// can't be the same ID
	if (dwToTaskID == m_dwFromTaskID)
		return FALSE;

	m_dwNewToTaskID = dwToTaskID;
	m_nStage = GCDDS_PICKINGCOMPLETED;

	// We're done
	DestroyWindow();

	return TRUE;
}

DWORD CGanttDependsDlg::GetFromTask() const
{
	switch (m_nMode)
	{
	case GCDDM_ADD:
		ASSERT(IsPickingToTask() || IsPickingCompleted());
		break;

	case GCDDM_EDIT:
		ASSERT(m_dwCurToTaskID);
		ASSERT(IsPickingToTask() || IsPickingCompleted());
		break;
		
	case GCDDM_DELETE:
		ASSERT(m_dwCurToTaskID);
		ASSERT(IsPickingCompleted());
		break;
		
	default:
		ASSERT(0);
		break;
	}

	ASSERT(m_dwFromTaskID);
	return m_dwFromTaskID;
}

DWORD CGanttDependsDlg::GetFromDependency(DWORD& dwCurToTaskID) const
{
	switch (m_nMode)
	{
	case GCDDM_EDIT:
		ASSERT(IsPickingToTask() || IsPickingCompleted());
		break;

	case GCDDM_DELETE:
		ASSERT(IsPickingCompleted());
		break;

	case GCDDM_ADD:
	default:
		ASSERT(0);
		break;
	}
	
	ASSERT(m_dwFromTaskID);
	ASSERT(m_dwCurToTaskID);
	
	dwCurToTaskID = m_dwCurToTaskID;
	return m_dwFromTaskID;
}

DWORD CGanttDependsDlg::GetToTask() const
{
	switch (m_nMode)
	{
	case GCDDM_EDIT:
	case GCDDM_ADD:
		ASSERT(IsPickingCompleted());
		break;
		
	case GCDDM_DELETE:
	default:
		ASSERT(0);
		break;
	}
	
	ASSERT(m_dwFromTaskID);
	ASSERT(m_dwNewToTaskID);
	
	return m_dwNewToTaskID;
}

BOOL CGanttDependsDlg::IsPicking() const 
{ 
	return (IsPickingFromTask() || 
			IsPickingToTask() ||
			IsPickingFromDependency()); 
}

BOOL CGanttDependsDlg::OnHelpInfo(HELPINFO* lpHelpInfo)
{
	ASSERT(m_pParentWnd);

	if (m_pParentWnd)
	{
		lpHelpInfo->hItemHandle = *this;
		lpHelpInfo->iCtrlId = (IDD_DEPENDS_DIALOG + m_nMode);

		m_pParentWnd->SendMessage(WM_HELP, 0, (LPARAM)lpHelpInfo);
	}

	return TRUE;
}

void CGanttDependsDlg::OnHelpBtnClick()
{
	ASSERT(m_pParentWnd);

	HELPINFO hi = { sizeof(HELPINFO), 0 };

	hi.dwContextId = HELPINFO_WINDOW;
	::GetCursorPos(&hi.MousePos);

	OnHelpInfo(&hi);
}

void CGanttDependsDlg::UpdatePrompt()
{
	// so that UpdateData() will work
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	
	CStringArray aStages;
	const CString ENDL('\n'), TAB('\t');

	switch (m_nMode)
	{
	case GCDDM_ADD:
		if (IsPickingFromTask())
		{
			aStages.Add(CEnString(IDS_PICKINGFROMTASK));
		}
		else
		{
			aStages.Add(CEnString(IDS_PICKINGFROMTASK) + TAB + CEnString(IDS_PICKED) + ENDL);
			aStages.Add(CEnString(IDS_PICKINGTOTASKADD));
		}
		break;
		
	case GCDDM_EDIT:
		if (IsPickingFromDependency())
		{
			aStages.Add(CEnString(IDS_PICKINGFROMDEPEND_EDIT));
		}
		else
		{
			aStages.Add(CEnString(IDS_PICKINGFROMDEPEND_EDIT) + TAB + CEnString(IDS_PICKED) + ENDL);
			aStages.Add(CEnString(IDS_PICKINGTOTASKEDIT));
		}
		break;
		
	case GCDDM_DELETE:
		aStages.Add(CEnString(IDS_PICKINGFROMDEPEND_DELETE));
		break;
	}

	ASSERT(aStages.GetSize());

	m_sCurStage = Misc::FormatArrayAsNumberedList(aStages);
	UpdateData(FALSE);
}
