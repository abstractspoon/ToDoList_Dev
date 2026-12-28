// CiCalExporterOptionsDlg.cpp : implementation file
//
//////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "iCalExporterOptionsDlg.h"

#include "..\Interfaces\IHelp.h"

//////////////////////////////////////////////////////////////////////////
// CiCalExporterOptionsDlg dialog

IMPLEMENT_DYNAMIC(CiCalExporterOptionsDlg, CDialog)

CiCalExporterOptionsDlg::CiCalExporterOptionsDlg(ICALEXPORTAS nExportFormat, CWnd* pParent, LPCTSTR szHelpID)
	: 
	CDialog(IDD_EXPORTOPTIONSDIALOG, pParent),
	m_sHelpID(szHelpID),
	m_btnHelp(0, FALSE),
	m_icon(IDI_ICALENDAR),
	m_nExportFormat(nExportFormat)
{
}

CiCalExporterOptionsDlg::~CiCalExporterOptionsDlg()
{
}

void CiCalExporterOptionsDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Radio(pDX, IDC_EXPORTASVEVENT, m_nExportFormat);
}

BEGIN_MESSAGE_MAP(CiCalExporterOptionsDlg, CDialog)
	ON_WM_HELPINFO()
	ON_CONTROL(BN_CLICKED, IDHELP, OnClickHelpBtn)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CiCalExporterOptionsDlg message handlers

BOOL CiCalExporterOptionsDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SetIcon(m_icon, FALSE);
	m_btnHelp.Create(IDHELP, this);

	return TRUE;
}

ICALEXPORTAS CiCalExporterOptionsDlg::GetTaskExportFormat() const
{
	return (ICALEXPORTAS)m_nExportFormat;
}

BOOL CiCalExporterOptionsDlg::OnHelpInfo(HELPINFO* /*lpHelpInfo*/)
{
	if (m_pParentWnd)
		::SendMessage(*m_pParentWnd, WM_IH_DOHELP, 0, (LPARAM)(LPCTSTR)m_sHelpID);

	return TRUE; // always
}

void CiCalExporterOptionsDlg::OnClickHelpBtn()
{
	OnHelpInfo(NULL);
}