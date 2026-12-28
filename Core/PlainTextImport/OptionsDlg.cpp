// OptionsDlg.cpp : implementation file
//

#include "stdafx.h"
#include "PlainTextImport.h"
#include "OptionsDlg.h"

#include "..\Interfaces\IImportExport.h"

#include "..\shared\enstring.h"
#include "..\shared\dialoghelper.h"
#include "..\shared\fileregister.h"
#include "..\Shared\EnString.h"
#include "..\Shared\GraphicsMisc.h"

#include <math.h>

/////////////////////////////////////////////////////////////////////////////

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COptionsDlg dialog

COptionsDlg::COptionsDlg(BOOL bImport, BOOL bIncludeProject, LPCTSTR szIndent, CWnd* pParent, LPCTSTR szHelpID)
	: 
	CDialog(IDD_OPTIONSDIALOG, pParent), 
	m_bIncludeProject(bIncludeProject),
	m_sIndent(szIndent),
	m_sHelpID(szHelpID),
	m_btnHelp(0, FALSE),
	m_icon(CFileRegister::GetRegisteredIcon(_T("txt"))),
	m_sLabel(CEnString(bImport ? IDS_IMPORTLABEL : IDS_EXPORTLABEL)),
	m_sTitle(CEnString(bImport ? IDS_IMPORTTITLE : IDS_EXPORTTITLE)),
	m_sProjectLabel(CEnString(bImport ? IDS_IMPORTPROJECTLABEL : IDS_EXPORTPROJECTLABEL))
{
	if (m_sIndent == _T("\t"))
		m_nIndent = 0;
	else
		m_nIndent = -1; // initialized later
}


void COptionsDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_TABWIDTHS, m_cbIndent);
	DDX_Text(pDX, IDC_CBLABEL, m_sLabel);
	DDX_CBIndex(pDX, IDC_TABWIDTHS, m_nIndent);
	DDX_Check(pDX, IDC_PROJECTINCLUDED, m_bIncludeProject);

	if (pDX->m_bSaveAndValidate)
	{
		if (m_nIndent == 0)
			m_sIndent = _T("\t");
		else
		{
			CString sSpaces;
			m_cbIndent.GetLBText(m_nIndent, sSpaces);

			m_sIndent = CString(' ', _ttoi(sSpaces));
		}
	}
	else if (m_nIndent == -1)
	{
		CDialogHelper::SelectItemByValue(m_cbIndent, m_sIndent.GetLength());
	}
}

BEGIN_MESSAGE_MAP(COptionsDlg, CDialog)
	ON_WM_HELPINFO()
	ON_CONTROL(BN_CLICKED, IDHELP, OnClickHelpBtn)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////

BOOL COptionsDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	m_btnHelp.Create(IDHELP, this);
	
	SetWindowText(m_sTitle);
	SetDlgItemText(IDC_PROJECTINCLUDED, m_sProjectLabel);
	SetIcon(m_icon, FALSE);
	
	return TRUE;  
}

BOOL COptionsDlg::OnHelpInfo(HELPINFO* /*lpHelpInfo*/)
{
	if (m_pParentWnd)
		::SendMessage(*m_pParentWnd, WM_IIE_DOHELP, 0, (LPARAM)(LPCTSTR)m_sHelpID);

	return TRUE; // always
}

void COptionsDlg::OnClickHelpBtn()
{
	OnHelpInfo(NULL);
}
