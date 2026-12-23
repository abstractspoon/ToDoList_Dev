// InsertTableDlg.cpp : implementation file
//

#include "stdafx.h"
#include "RTFContentCtrl.h"
#include "InsertTableDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CInsertTableDlg dialog


CInsertTableDlg::CInsertTableDlg(CWnd* pParent)
	: 
	CDialog(IDD_INSERTTABLE_DIALOG, pParent),
	m_nNumRows(4), 
	m_nNumCols(4), 
	m_nColWidth(3),
	m_icon(IDR_RTFCOMMENTS),
	m_btnHelp(0, FALSE)
{
}


void CInsertTableDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_COLWIDTH, m_cbColWidth);
	DDX_Control(pDX, IDC_NUMCOLS, m_cbCols);
	DDX_Control(pDX, IDC_NUMROWS, m_cbRows);

	if (pDX->m_bSaveAndValidate)
	{
		CString sValue;

		GetDlgItemText(IDC_NUMCOLS, sValue);
		m_nNumCols = max(_ttoi(sValue), 1);

		GetDlgItemText(IDC_NUMROWS, sValue);
		m_nNumRows = max(_ttoi(sValue), 1);

		GetDlgItemText(IDC_COLWIDTH, sValue);
		m_nColWidth = max(_ttoi(sValue), 1);
	}
	else
	{
		CString sValue;

		sValue.Format(_T("%d"), m_nNumCols);
		m_cbCols.SelectString(-1, sValue);
		
		sValue.Format(_T("%d"), m_nNumRows);
		m_cbRows.SelectString(-1, sValue);
		
		sValue.Format(_T("%d"), m_nColWidth);
		m_cbColWidth.SelectString(-1, sValue);
	}
}

BEGIN_MESSAGE_MAP(CInsertTableDlg, CDialog)
	ON_WM_HELPINFO()
	ON_CONTROL(BN_CLICKED, IDHELP, OnHelpBtnClick)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////

BOOL CInsertTableDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	VERIFY(m_btnHelp.Create(IDHELP, this));

	SetIcon(m_icon, FALSE);

	return TRUE;  
}

BOOL CInsertTableDlg::OnHelpInfo(HELPINFO* lpHelpInfo)
{
	ASSERT(m_pParentWnd);

	if (m_pParentWnd)
	{
		lpHelpInfo->hItemHandle = *this;
		lpHelpInfo->iCtrlId = IDD_INSERTTABLE_DIALOG;

		m_pParentWnd->SendMessage(WM_HELP, 0, (LPARAM)lpHelpInfo);
	}

	return TRUE;
}

void CInsertTableDlg::OnHelpBtnClick()
{
	ASSERT(m_pParentWnd);

	HELPINFO hi = { sizeof(HELPINFO), 0 };

	hi.dwContextId = HELPINFO_WINDOW;
	::GetCursorPos(&hi.MousePos);

	OnHelpInfo(&hi);
}
