#if !defined(AFX_TDLABOUTDLG_H__01356A22_314F_49D5_B39F_A087106574AE__INCLUDED_)
#define AFX_TDLABOUTDLG_H__01356A22_314F_49D5_B39F_A087106574AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TDLAboutDlg.h : header file
//
/////////////////////////////////////////////////////////////////////////////

#include "..\Shared\entoolbar.h"
#include "..\Shared\toolbarhelper.h"
#include "..\Shared\fileEdit.h"
#include "..\Shared\Icon.h"

#include "..\3rdparty\xhtmlstatic.h"

/////////////////////////////////////////////////////////////////////////////
// CTDLAboutDlg dialog

class CTDLAboutDlg : public CDialog
{
public:
	CTDLAboutDlg(const CString& sAppTitle, CWnd* pParent = NULL);

protected:
	CEdit			m_eAppTitle;
	CXHTMLStatic	m_stLicense;
	CListCtrl		m_lcContributors;
	CString			m_sAppTitle;
	CString			m_sLicense;
	CString			m_sAppFilePath;
	CString			m_sPrefsFilePath;
	CEnToolBar		m_toolbar;
	CToolbarHelper	m_tbHelper;
	CImageList		m_ilSize;
	CFont			m_fontAppTitle;
	CFileEdit		m_eAppFile, m_ePrefsFile;
	CIcon			m_iconReg;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

protected:
	afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo);
	afx_msg LRESULT OnFileEditDisplayFile(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnFileEditGetFileIcon(WPARAM wp, LPARAM lp);

	DECLARE_MESSAGE_MAP()

protected:
	static CString GetRegEditPath();
};

#endif // !defined(AFX_TDLABOUTDLG_H__01356A22_314F_49D5_B39F_A087106574AE__INCLUDED_)
