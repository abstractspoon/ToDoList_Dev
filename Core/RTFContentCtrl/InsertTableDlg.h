#if !defined(AFX_INSERTTABLEDLG_H__28F40381_2704_436A_B88B_6FABCE98AF52__INCLUDED_)
#define AFX_INSERTTABLEDLG_H__28F40381_2704_436A_B88B_6FABCE98AF52__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// InsertTableDlg.h : header file
//
/////////////////////////////////////////////////////////////////////////////

#include "..\shared\icon.h"
#include "..\shared\WinHelpButton.h"

/////////////////////////////////////////////////////////////////////////////
// CInsertTableDlg dialog

class CInsertTableDlg : public CDialog
{
// Construction
public:
	CInsertTableDlg(CWnd* pParent = NULL);

	int GetNumRows() const { return m_nNumRows; }
	int GetNumColumns() const { return m_nNumCols; }
	int GetColumnWidth() const { return m_nColWidth; }

protected:
	CComboBox m_cbColWidth;
	CComboBox m_cbCols;
	CComboBox m_cbRows;
	CIcon m_icon;
	CWinHelpButton m_btnHelp;

	int		m_nNumRows;
	int		m_nNumCols;
	int		m_nColWidth;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();

protected:
	afx_msg BOOL OnHelpInfo(HELPINFO* lpHelpInfo);
	afx_msg void OnHelpBtnClick();
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INSERTTABLEDLG_H__28F40381_2704_436A_B88B_6FABCE98AF52__INCLUDED_)
