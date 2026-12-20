// TDLCommentsCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "TDLCommentsCtrl.h"
#include "TDCContentMgr.h"

#include "..\shared\graphicsmisc.h"
#include "..\shared\dlgunits.h"
#include "..\shared\misc.h"
#include "..\shared\autoflag.h"
#include "..\shared\themed.h"
#include "..\shared\enstring.h"
#include "..\shared\winclasses.h"
#include "..\shared\wclassdefines.h"

#include "..\Interfaces\contentMgr.h"
#include "..\interfaces\icontentcontrol.h"
#include "..\Interfaces\Preferences.h"
#include "..\Interfaces\IUIExtension.h"

#include "..\3rdparty\XNamedColors.h"

/////////////////////////////////////////////////////////////////////////////

enum
{
	IDC_COMBOLABEL = 1001,
	IDC_COMBO,
	IDC_CTRL,
};

const int LABELLEN_DLU = 40;

/////////////////////////////////////////////////////////////////////////////
// CTDLCommentsCtrl dialog

IMPLEMENT_DYNAMIC(CTDLCommentsCtrl, CRuntimeDlg)

CTDLCommentsCtrl::CTDLCommentsCtrl(BOOL bShowLabel, BOOL bShowToolbar, int nComboLenDLU, 
								   const CTDCContentMgr* pMgrContent, const CShortcutManager* pMsgShortcuts)
	:
	m_pMgrContent(pMgrContent), 
	m_pMgrShortcuts(pMsgShortcuts),
	m_cbCommentsFmt(pMgrContent, IDI_NULL),
	m_hContentFont(NULL),
	m_bReadOnlyComments(FALSE),
	m_bShowLabel(bShowLabel),
	m_bShowToolbar(bShowToolbar),
	m_bUpdatingFormat(FALSE)
{
	int nComboOffsetDLU = 0;

	if (m_bShowLabel)
	{
		AddRCControl(_T("CONTROL"), WC_STATIC, CEnString(IDS_TDC_FIELD_COMMENTS), SS_CENTERIMAGE, 0, 0, 1, LABELLEN_DLU, 12, IDC_COMBOLABEL);
		nComboOffsetDLU = (LABELLEN_DLU + 3);
	}

	AddRCControl(_T("CONTROL"), WC_COMBOBOX, _T(""), 
					CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS | WS_VSCROLL | WS_TABSTOP,
					0, nComboOffsetDLU, 0, nComboLenDLU, 200, IDC_COMBO);
}

CTDLCommentsCtrl::~CTDLCommentsCtrl()
{
}

void CTDLCommentsCtrl::DoDataExchange(CDataExchange* pDX)
{
	CRuntimeDlg::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_COMBO, m_cbCommentsFmt);
}

BEGIN_MESSAGE_MAP(CTDLCommentsCtrl, CRuntimeDlg)
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_WM_SETFOCUS()
	ON_WM_HELPINFO()
	ON_CBN_SELENDOK(IDC_COMBO, OnSelchangeCommentsformat)
	ON_REGISTERED_MESSAGE(WM_ICC_CONTENTCHANGE, OnCommentsChange)
	ON_REGISTERED_MESSAGE(WM_ICC_KILLFOCUS, OnCommentsKillFocus)
	ON_REGISTERED_MESSAGE(WM_ICC_WANTSPELLCHECK, OnCommentsWantSpellCheck)
	ON_REGISTERED_MESSAGE(WM_ICC_DOHELP, OnCommentsDoHelp)
	ON_REGISTERED_MESSAGE(WM_IUI_DOHELP, OnCommentsDoHelp)
	ON_REGISTERED_MESSAGE(WM_ICC_GETCLIPBOARD, OnCommentsGetClipboard)
	ON_REGISTERED_MESSAGE(WM_ICC_HASCLIPBOARD, OnCommentsHasClipboard)
	ON_REGISTERED_MESSAGE(WM_ICC_TASKLINK, OnCommentsTaskLink)
	ON_REGISTERED_MESSAGE(WM_ICC_FAILEDLINK, OnCommentsFailedLink)
	ON_REGISTERED_MESSAGE(WM_ICC_GETLINKTOOLTIP, OnCommentsGetTooltip)
	ON_REGISTERED_MESSAGE(WM_ICC_GETATTRIBUTELIST, OnCommentsGetAttributeList)
	ON_WM_DESTROY()
	ON_WM_ENABLE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTDLCommentsCtrl message handlers

BOOL CTDLCommentsCtrl::Create(CWnd* pParent, UINT nID, const CRect& rPos)
{
	SetBordersDLU(0);

	return CRuntimeDlg::Create(NULL, (WS_CHILD | WS_VISIBLE | WS_TABSTOP | DS_SETFONT), 
								WS_EX_CONTROLPARENT, rPos, pParent, nID);
}

BOOL CTDLCommentsCtrl::OnInitDialog()
{
	CRuntimeDlg::OnInitDialog();

	m_cfLastCustom.Empty();
	m_LastCustomComments.Empty();

	if (!m_sComboPrompt.IsEmpty())
		m_mgrPrompts.SetComboPrompt(m_cbCommentsFmt, m_sComboPrompt);

	// Toolbar
	if (m_bShowToolbar)
	{
		UINT nStyle = (WS_VISIBLE | WS_CHILD | CBRS_ALIGN_TOP | CBRS_TOOLTIPS);

		if (m_toolbar.CreateEx(this, (TBSTYLE_FLAT | TBSTYLE_WRAPABLE), nStyle))
		{
			m_toolbar.SetBackgroundColor(m_theme.crAppBackLight);
			m_toolbar.SetHotColor(m_theme.crToolbarHot);

			VERIFY(m_toolbar.LoadToolBar(IDR_COMMENTS_DATETIME_TOOLBAR, IDB_DATETIME_TOOLBAR_STD, colorMagenta));

			if (m_pMgrShortcuts)
				m_tbHelper.Initialize(&m_toolbar, m_pMgrShortcuts);

			// Need care to ensure toolbar does not encroach on content window 
			CRect rToolbar = GetChildRect(&m_cbCommentsFmt);
			int nMaxHeight = (rToolbar.bottom + CDlgUnits(this).ToPixelsY(2));

			m_toolbar.Resize(m_toolbar.GetMinReqLength(), CPoint((rToolbar.right + 10), 0), nMaxHeight);
		}
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CTDLCommentsCtrl::SetWindowPrompts(LPCTSTR szComboPrompt, LPCTSTR szCommentsPrompt)
{
	ASSERT(GetSafeHwnd());

	m_sComboPrompt = szComboPrompt;
	m_sCommentsPrompt = szCommentsPrompt;

	if (m_cbCommentsFmt.GetSafeHwnd())
		m_mgrPrompts.SetComboPrompt(m_cbCommentsFmt, szComboPrompt);

	if (m_ctrlComments.GetSafeHwnd() && CWinClasses::IsEditControl(m_ctrlComments))
		m_mgrPrompts.SetEditPrompt(m_ctrlComments, szCommentsPrompt, TRUE);
}

void CTDLCommentsCtrl::SetContentFont(HFONT hFont)
{
	ASSERT(hFont);

	m_hContentFont = hFont;

	if (m_ctrlComments.GetSafeHwnd())
		m_ctrlComments.SetContentFont(hFont);
}

void CTDLCommentsCtrl::SetCtrlStates(RT_CTRLSTATE nComboState, RT_CTRLSTATE nCommentsState)
{
	switch (nComboState)
	{
		case RTCS_ENABLED:
			m_cbCommentsFmt.EnableWindow(TRUE);
			break;

		case RTCS_DISABLED:
		case RTCS_READONLY:
			m_cbCommentsFmt.EnableWindow(FALSE);
			break;
	}

	switch (nCommentsState)
	{
		case RTCS_ENABLED:
			m_ctrlComments.EnableWindow(TRUE);
			m_ctrlComments.SetReadOnly(FALSE);
			m_bReadOnlyComments = FALSE;
			break;

		case RTCS_DISABLED:
			if (m_ctrlComments.HasFocus())
				GetParent()->SetFocus();

			m_ctrlComments.EnableWindow(FALSE);
			break;

		case RTCS_READONLY:
			m_ctrlComments.EnableWindow(TRUE);
			m_ctrlComments.SetReadOnly(TRUE);
			m_bReadOnlyComments = TRUE;
			break;
	}
}

void CTDLCommentsCtrl::OnSize(UINT nType, int cx, int cy)
{
	CRuntimeDlg::OnSize(nType, cx, cy);

	if (m_ctrlComments.GetSafeHwnd())
	{
		if (m_bShowLabel)
		{
			// Use the combo to position its label
			CRect rCombo = CDialogHelper::GetChildRect(&m_cbCommentsFmt);
			CRect rLabel = CDialogHelper::GetCtrlRect(this, IDC_COMBOLABEL);

			rLabel.top = rCombo.top;
			rLabel.bottom = rCombo.bottom;

			GetDlgItem(IDC_COMBOLABEL)->MoveWindow(rLabel);
		}
		
		CRect rComments;
		CalcCommentsCtrlRect(rComments, cx, cy);

		m_ctrlComments.MoveWindow(rComments, FALSE);

		// Make sure the area above the comments field is redrawn
		Invalidate(TRUE);
	}
}

HBRUSH CTDLCommentsCtrl::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CRuntimeDlg::OnCtlColor(pDC, pWnd, nCtlColor);

	if (m_bShowLabel && (nCtlColor == CTLCOLOR_STATIC))
	{
		pDC->SetTextColor(m_theme.crAppText);

		if (m_brBack.GetSafeHandle())
		{
			pDC->SetBkMode(TRANSPARENT);
			hbr = m_brBack;
		}
	}

	return hbr;
}

BOOL CTDLCommentsCtrl::OnEraseBkgnd(CDC* pDC)
{
	if (m_theme.crAppBackLight != CLR_NONE)
	{
		// clip out our children
		CSaveDC sdc(pDC);
		
		ExcludeCtrl(this, IDC_COMBO, pDC);
		ExcludeCtrl(this, IDC_CTRL, pDC);

		if (m_bShowLabel)
			ExcludeCtrl(this, IDC_COMBOLABEL, pDC);

		ExcludeChild(&m_toolbar, pDC);

		CRect rClient;
		GetClientRect(rClient);

		pDC->FillSolidRect(rClient, m_theme.crAppBackLight);
		return TRUE;
	}

	return CRuntimeDlg::OnEraseBkgnd(pDC);
}

void CTDLCommentsCtrl::OnSelchangeCommentsformat() 
{
	// Cache current content
	CString sOldTextContent;
	CBinaryData oldCustomContent;
	CONTENTFORMAT cfOld = m_ctrlComments.GetContentFormat();
	BOOL bHadContent = GetContent(sOldTextContent, oldCustomContent);

	// Restore content if there was any
	if (UpdateControlFormat())
	{
		if (bHadContent)
		{
			CONTENTFORMAT cfNew = m_ctrlComments.GetContentFormat();

			if (!cfOld.FormatIsText() && cfNew.FormatIsText())
			{
				// If switching to a text format from a binary format
				// we save off the binary in case they decide to switch 
				// back without having made an edit
				m_cfLastCustom = cfOld;
				m_LastCustomComments = oldCustomContent;

				m_ctrlComments.SetTextContent(sOldTextContent, TRUE);
			}
			else
			{
				if (m_cfLastCustom == cfNew)
				{
					// if the new format is the same as the 'last' one
					// then restore the 'last' custom comments
					m_ctrlComments.SetContent(m_LastCustomComments, TRUE);
				}
				else
				{ 
					// just set the text format content
					m_ctrlComments.SetTextContent(sOldTextContent, TRUE);
				}

				m_cfLastCustom.Empty();
				m_LastCustomComments.Empty();
			}
		}
	}

	// Notify Parent
	GetParent()->SendMessage(WM_COMMAND, MAKEWPARAM(GetDlgCtrlID(), CBN_SELENDOK), (LPARAM)GetSafeHwnd());
}

BOOL CTDLCommentsCtrl::UpdateControlFormat()
{
	ASSERT(GetSafeHwnd());

	CONTENTFORMAT cf;
	m_cbCommentsFmt.GetSelectedFormat(cf);

	return UpdateControlFormat(cf);
}

BOOL CTDLCommentsCtrl::UpdateControlFormat(const CONTENTFORMAT& cfNew)
{
	CAutoFlag af(m_bUpdatingFormat, TRUE);

	ASSERT(m_pMgrContent && (m_pMgrContent->FindContent(cfNew) != -1));
	ASSERT(GetSafeHwnd());

	CONTENTFORMAT cfOld = m_ctrlComments.GetContentFormat();

	// save outgoing content prefs 
	if (!cfOld.IsEmpty() && (cfNew != cfOld))
		SavePreferences();

	if (cfNew == cfOld)
		return FALSE;

	CRect rComments;
	CalcCommentsCtrlRect(rComments);

	DWORD dwStyle = (WS_VISIBLE | WS_TABSTOP | WS_CHILD | WS_CLIPSIBLINGS); 

	if (!m_pMgrContent->CreateContentControl(cfNew, m_ctrlComments, 
		IDC_CTRL, dwStyle, WS_EX_CLIENTEDGE, rComments, *this))
	{
		return FALSE;
	}

	if (CThemed::IsAppThemed())
		m_ctrlComments.SetUITheme(m_theme);
	
	if (m_hContentFont)
		m_ctrlComments.SetContentFont(m_hContentFont);

	m_ctrlComments.SetReadOnly(m_bReadOnlyComments);

	if (CWinClasses::IsEditControl(m_ctrlComments))
		m_mgrPrompts.SetEditPrompt(m_ctrlComments, m_sCommentsPrompt);
	
	LoadPreferences(FALSE);

	return TRUE;
}

void CTDLCommentsCtrl::CalcCommentsCtrlRect(CRect& rCtrl, int cx, int cy) const
{
	ASSERT(GetSafeHwnd());

	if ((cx == 0) || (cy == 0))
		GetClientRect(rCtrl);
	else
		rCtrl.SetRect(0, 0, cx, cy);

	CRect rCombo = GetCtrlRect(IDC_COMBO);
	rCtrl.top = (rCombo.bottom + CDlgUnits(this).ToPixelsY(2));
}

LRESULT CTDLCommentsCtrl::OnCommentsChange(WPARAM wParam, LPARAM lParam)
{
	if (!m_ctrlComments.IsSettingContent())
	{
		// An edit means there is no going back
		m_cfLastCustom.Empty();
		m_LastCustomComments.Empty();

		// Forward to parent
		return GetParent()->SendMessage(WM_ICC_CONTENTCHANGE, wParam, lParam);
	}

	// else
	return 0L;
}

BOOL CTDLCommentsCtrl::OnHelpInfo(HELPINFO* lpHelpInfo)
{
	if (m_ctrlComments.HasFocus() && m_ctrlComments.IsWinForms())
		return m_ctrlComments.SendMessage(WM_HELP, 0, (LPARAM)lpHelpInfo);

	// else
	AfxGetApp()->WinHelp(IDD_COMMENTS_CTRL);
	return TRUE;
}

LRESULT CTDLCommentsCtrl::OnCommentsDoHelp(WPARAM wParam, LPARAM lParam)
{
	// Forward to parent
	return GetParent()->SendMessage(WM_ICC_DOHELP, wParam, lParam);
}

LRESULT CTDLCommentsCtrl::OnCommentsKillFocus(WPARAM wParam, LPARAM lParam)
{
	// Forward to parent
	return GetParent()->SendMessage(WM_ICC_KILLFOCUS, wParam, lParam);
}

LRESULT CTDLCommentsCtrl::OnCommentsWantSpellCheck(WPARAM wParam, LPARAM lParam)
{
	// Forward to parent
	return GetParent()->SendMessage(WM_ICC_WANTSPELLCHECK, wParam, lParam);
}

LRESULT CTDLCommentsCtrl::OnCommentsGetClipboard(WPARAM wParam, LPARAM lParam)
{
	// Forward to parent
	return GetParent()->SendMessage(WM_ICC_GETCLIPBOARD, wParam, lParam);
}

LRESULT CTDLCommentsCtrl::OnCommentsHasClipboard(WPARAM wParam, LPARAM lParam)
{
	// Forward to parent
	return GetParent()->SendMessage(WM_ICC_HASCLIPBOARD, wParam, lParam);
}

LRESULT CTDLCommentsCtrl::OnCommentsTaskLink(WPARAM wParam, LPARAM lParam)
{
	// Forward to parent
	return GetParent()->SendMessage(WM_ICC_TASKLINK, wParam, lParam);
}

LRESULT CTDLCommentsCtrl::OnCommentsFailedLink(WPARAM wParam, LPARAM lParam)
{
	// Forward to parent
	return GetParent()->SendMessage(WM_ICC_FAILEDLINK, wParam, lParam);
}

LRESULT CTDLCommentsCtrl::OnCommentsGetTooltip(WPARAM wParam, LPARAM lParam)
{
	// Forward to parent
	return GetParent()->SendMessage(WM_ICC_GETLINKTOOLTIP, wParam, lParam);
}

LRESULT CTDLCommentsCtrl::OnCommentsGetAttributeList(WPARAM wParam, LPARAM lParam)
{
	// Forward to parent
	return GetParent()->SendMessage(WM_ICC_GETATTRIBUTELIST, wParam, lParam);
}

void CTDLCommentsCtrl::SetUITheme(const CUIThemeFile& theme)
{
	ASSERT(GetSafeHwnd());

	m_theme = theme;

	if (m_bShowLabel)
	{
		GraphicsMisc::VerifyDeleteObject(m_brBack);

		if (m_theme.crAppBackLight != CLR_NONE)
			m_brBack.CreateSolidBrush(m_theme.crAppBackLight);
	}

	m_ctrlComments.SetUITheme(m_theme);

	if (m_bShowToolbar)
	{
		ASSERT(m_toolbar.GetSafeHwnd());

		m_toolbar.SetBackgroundColor(m_theme.crAppBackLight);
		m_toolbar.SetHotColor(m_theme.crToolbarHot);

		// Rescale images because we assume background colour has changed
		if (GraphicsMisc::WantDPIScaling())
			m_toolbar.SetImage(IDB_DATETIME_TOOLBAR_STD, colorMagenta);
	}

	Invalidate();
}

BOOL CTDLCommentsCtrl::GetContent(CString& sTextContent, CBinaryData& customContent) const
{
	int nTextLen = m_ctrlComments.GetTextContent(sTextContent);
	int nCustLen = m_ctrlComments.GetContent(customContent);

	if ((nTextLen < 0) || (nCustLen < 0))
	{
		sTextContent.Empty();
		customContent.Empty();

		return -1;
	}

	// else
	return (nTextLen > 0) || (nCustLen > 0);
}

BOOL CTDLCommentsCtrl::SetContent(const CString& sTextContent, const CBinaryData& customContent, BOOL bResetSelection)
{
	BOOL bSet = (!customContent.IsEmpty() && m_ctrlComments.SetContent(customContent, bResetSelection));

	if (!bSet)
		bSet = m_ctrlComments.SetTextContent(sTextContent, bResetSelection);

	if (bSet)
	{
		// An edit means there is no going back
		m_cfLastCustom.Empty();
		m_LastCustomComments.Empty();
	}

	return bSet;
}

BOOL CTDLCommentsCtrl::InsertTextContent(LPCWSTR szContent, BOOL bAtEnd)
{
	return m_ctrlComments.InsertTextContent(szContent, bAtEnd);
}

void CTDLCommentsCtrl::ClearContent()
{
	m_ctrlComments.SetTextContent(_T(""), FALSE);
}

BOOL CTDLCommentsCtrl::FindReplaceAll(LPCTSTR szFind, LPCTSTR szReplace, BOOL bCaseSensitive, BOOL bWholeWord)
{
	return m_ctrlComments.FindReplaceAll(szFind, szReplace, bCaseSensitive, bWholeWord);
}

BOOL CTDLCommentsCtrl::GetSelectedFormat(CONTENTFORMAT& cf) const
{
	return (m_cbCommentsFmt.GetSelectedFormat(cf) != CB_ERR);
}

BOOL CTDLCommentsCtrl::SetSelectedFormat(const CONTENTFORMAT& cf)
{
	CONTENTFORMAT cfSel;
	m_cbCommentsFmt.GetSelectedFormat(cfSel);

	if (m_ctrlComments.GetSafeHwnd() && (cf == cfSel))
		return TRUE;

	if (m_cbCommentsFmt.SetSelectedFormat(cf) == CB_ERR)
	{
		// If multiple formats or an unknown format
		// use simple text as a fallback
		UpdateControlFormat(m_pMgrContent->GetSimpleTextContentFormat());
		return FALSE;
	}

	// else
	UpdateControlFormat(cf);
	return TRUE;
}

void CTDLCommentsCtrl::SavePreferences() const 
{ 
	CPreferences prefs;
	CString sKey = GetPreferencesKey();

	m_ctrlComments.SavePreferences(prefs, sKey); 
}

void CTDLCommentsCtrl::LoadPreferences(BOOL bAppOnly) 
{ 
	CPreferences prefs;
	CString sKey = GetPreferencesKey();

	m_ctrlComments.LoadPreferences(prefs, sKey, bAppOnly); 
}

CString CTDLCommentsCtrl::GetPreferencesKey() const
{
	CString sKey;

	if (!m_sPrefsFilePath.IsEmpty())
		sKey.Format(_T("FileStates\\%s"), CPreferences::KeyFromFile(m_sPrefsFilePath));
	else
		sKey = _T("FileStates\\Default");

	return sKey;
}

void CTDLCommentsCtrl::OnDestroy()
{
	SavePreferences();

	m_ctrlComments.Release();

	CRuntimeDlg::OnDestroy();
}

void CTDLCommentsCtrl::OnEnable(BOOL bEnable)
{
	CRuntimeDlg::OnEnable(bEnable);

	m_cbCommentsFmt.EnableWindow(bEnable);
	::EnableWindow(m_ctrlComments, bEnable);

	if (bEnable)
		m_ctrlComments.SetReadOnly(m_bReadOnlyComments);
}

void CTDLCommentsCtrl::SetPreferencesFilePath(LPCTSTR szFilePath) 
{ 
	if (!Misc::IsEmpty(szFilePath) && (m_sPrefsFilePath != szFilePath))
	{
		m_sPrefsFilePath = szFilePath; 
		LoadPreferences(FALSE);
	}
}

void CTDLCommentsCtrl::OnSetFocus(CWnd* /*pOldWnd*/)
{
	m_ctrlComments.SetFocus();
}

void CTDLCommentsCtrl::UpdateAppPreferences()
{
	LoadPreferences(TRUE);
}

BOOL CTDLCommentsCtrl::IsCommentsEditable() const
{
	return (!m_bReadOnlyComments && IsWindowEnabled() && ::IsWindowEnabled(m_ctrlComments));
}
