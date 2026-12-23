#if !defined(AFX_EDITALLOCATIONSDLG_H__FD7C8871_4DBB_44D4_B451_1979DADA4D87__INCLUDED_)
#define AFX_EDITALLOCATIONSDLG_H__FD7C8871_4DBB_44D4_B451_1979DADA4D87__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////

#include "EditAllocationsListCtrl.h"

#include "..\shared\Icon.h"
#include "..\shared\WinHelpButton.h"

/////////////////////////////////////////////////////////////////////////////

class CEditAllocationsDlg : public CDialog
{
public:
	CEditAllocationsDlg(const WORKLOADITEM& wi, const CStringArray& aAllocTo, LPCTSTR szAllocTo, CWnd* pParent = NULL);

	const WORKLOADITEM& GetAllocations() const;

protected:
	CEditAllocationsListCtrl m_lcAllocations;
	CString	m_sTaskTitle;
	CString	m_sAllocTo;
	CIcon m_icon;
	CWinHelpButton m_btnHelp;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();

protected:
	afx_msg BOOL OnHelpInfo(HELPINFO* lpHelpInfo);
	afx_msg void OnHelpBtnClick();
	DECLARE_MESSAGE_MAP()
};

#endif // !defined(AFX_EDITALLOCATIONSDLG_H__FD7C8871_4DBB_44D4_B451_1979DADA4D87__INCLUDED_)
