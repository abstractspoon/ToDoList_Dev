#pragma once

#if !defined(AFX_ICALEXPORTEROPTIONSDLG_H__5CDCA505_6C5C_4342_8F80_67368C7EE6A5__INCLUDED_)
#define AFX_ICALEXPORTEROPTIONSDLG_H__5CDCA505_6C5C_4342_8F80_67368C7EE6A5__INCLUDED_

#include "iCalExporter.h"

#include "..\Shared\WinHelpButton.h"

//////////////////////////////////////////////////////////////////////////
// CiCalExporterOptionsDlg dialog

class CiCalExporterOptionsDlg : public CDialog
{
	DECLARE_DYNAMIC(CiCalExporterOptionsDlg)

public:
	CiCalExporterOptionsDlg(ICALEXPORTAS nExportFormat, CWnd* pParent, LPCTSTR szHelpID);
	virtual ~CiCalExporterOptionsDlg();

	ICALEXPORTAS GetTaskExportFormat() const;

protected:
	int m_nExportFormat;
	CString m_sHelpID;

	CWinHelpButton m_btnHelp;
	CIcon m_icon;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();

protected:
	afx_msg BOOL OnHelpInfo(HELPINFO* lpHelpInfo);
	afx_msg void OnClickHelpBtn();
	DECLARE_MESSAGE_MAP()
};

#endif // !defined(AFX_ICALEXPORTEROPTIONSDLG_H__5CDCA505_6C5C_4342_8F80_67368C7EE6A5__INCLUDED_)
