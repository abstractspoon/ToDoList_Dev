#if !defined(AFX_GANTTCREATEDEPENDSDLG_H__813AC0DB_65CE_4CD8_823B_814838F5E898__INCLUDED_)
#define AFX_GANTTCREATEDEPENDSDLG_H__813AC0DB_65CE_4CD8_823B_814838F5E898__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////

#include "GanttStruct.h"

#include "..\shared\icon.h"
#include "..\shared\WinHelpButton.h"

/////////////////////////////////////////////////////////////////////////////

enum GCDD_MODE
{
	GCDDM_NONE = -1,
	GCDDM_ADD,
	GCDDM_EDIT,
	GCDDM_DELETE,
};

/////////////////////////////////////////////////////////////////////////////

class CGanttDependsDlg : public CDialog, public IGanttDependencyEditor
{
public:
	CGanttDependsDlg(CWnd* pParent = NULL);
	virtual ~CGanttDependsDlg() {}

	BOOL Create(GCDD_MODE nMode, CWnd* pParent);
	GCDD_MODE GetMode() const;

	// CGanttDependencyEditor interface
	BOOL SetFromTask(DWORD dwFromTaskID);
	BOOL SetFromDependency(DWORD dwFromTaskID, DWORD dwCurToTaskID);
	BOOL SetToTask(DWORD dwToTaskID);
	
	DWORD GetFromTask() const;
	DWORD GetFromDependency(DWORD& dwCurToTaskID) const;
	DWORD GetToTask() const;

	BOOL IsPicking() const;

	BOOL IsPickingFromTask() const			{ return (m_nStage == GCDDS_PICKINGFROMTASK); }
	BOOL IsPickingFromDependency() const	{ return (m_nStage == GCDDS_PICKINGFROMDEPEND); }
	BOOL IsPickingToTask() const			{ return (m_nStage == GCDDS_PICKINGTOTASK); }
	BOOL IsPickingCancelled() const			{ return (m_nStage == GCDDS_PICKINGCANCELLED); }
	BOOL IsPickingCompleted() const			{ return (m_nStage == GCDDS_PICKINGCOMPLETED); }

	BOOL IsAdding() const	{ return (m_nMode == GCDDM_ADD); }
	BOOL IsEditing() const	{ return (m_nMode == GCDDM_EDIT); }
	BOOL IsDeleting() const { return (m_nMode == GCDDM_DELETE); }

	void Cancel();

protected:
	CString	m_sCurStage;
	DWORD m_dwFromTaskID, m_dwCurToTaskID, m_dwNewToTaskID;
	GCDD_MODE m_nMode;
	CIcon m_icon;
	CWinHelpButton m_btnHelp;

	enum GCDD_STAGE
	{
		GCDDS_PICKINGCANCELLED = -1,
		GCDDS_PICKINGFROMTASK,
		GCDDS_PICKINGFROMDEPEND,
		GCDDS_PICKINGTOTASK,
		GCDDS_PICKINGCOMPLETED,
	};
	GCDD_STAGE m_nStage;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnOK() {}
	virtual void OnCancel();
	virtual BOOL OnInitDialog();

protected:
	afx_msg void OnDestroy();
	afx_msg BOOL OnHelpInfo(HELPINFO* lpHelpInfo);
	afx_msg void OnHelpBtnClick();
	DECLARE_MESSAGE_MAP()

protected:
	void UpdatePrompt();
	BOOL DoModal() { ASSERT(0); return TRUE; }
	void Cancel(BOOL bDestroyWindow);
};

#endif // !defined(AFX_GANTTCREATEDEPENDSDLG_H__813AC0DB_65CE_4CD8_823B_814838F5E898__INCLUDED_)
