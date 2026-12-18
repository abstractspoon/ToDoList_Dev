#if !defined(AFX_TDLTOOLBARBUTTONLISTCTRL_H__EC516D86_028E_4C45_B46C_CCEA9E27AA76__INCLUDED_)
#define AFX_TDLTOOLBARBUTTONLISTCTRL_H__EC516D86_028E_4C45_B46C_CCEA9E27AA76__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////

#include "TDLCustomToolbar.h" // for CToolbarButtonArray

#include "..\Shared\MenuComboBox.h"
#include "..\Shared\InputListCtrl.h"
#include "..\Shared\Icon.h"

/////////////////////////////////////////////////////////////////////////////

class CTDLToolbarButtonListCtrl : public CInputListCtrl
{
public:
	CTDLToolbarButtonListCtrl(const CTDCImageList& ilIcons);
	virtual ~CTDLToolbarButtonListCtrl();

	BOOL HasButtons() const;
	int GetButtons(CTDCToolbarButtonArray& aButtons) const;
	void SetButtons(const CTDCToolbarButtonArray& aButtons);
	UINT GetLastButtonID() const;

	BOOL CanMoveSelectedButtonUp() const;
	BOOL CanMoveSelectedButtonDown() const;
	BOOL CanDeleteSelectedButton() const;
	BOOL CanDuplicateSelectedButton() const;

	BOOL MoveSelectedButtonUp();
	BOOL MoveSelectedButtonDown();
	BOOL DeleteSelectedButton();
	BOOL DuplicateSelectedButton();

protected:
	CMenuComboBox m_cbMenuItems;
	CTDCToolbarButtonArray m_aButtons;
	CIcon m_iconBrowse;

	const CTDCImageList& m_ilImages;

protected:
	afx_msg void OnMenuItemCancel();
	afx_msg void OnMenuItemOK();

	DECLARE_MESSAGE_MAP()

protected:
	virtual void InitState();
	virtual void EditCell(int nItem, int nCol, BOOL bBtnClick);
	virtual void PrepareControl(CWnd& ctrl, int nRow, int nCol);
	virtual void DrawCellText(CDC* pDC, int nRow, int nCol, const CRect& rText, const CString& sText, COLORREF crText, UINT nDrawTextFlags);
	virtual BOOL DrawButton(CDC* pDC, int nRow, int nCol, const CString& sText, BOOL bSelected, CRect& rButton);
	virtual BOOL CanEditCell(int nRow, int nCol) const;
	virtual BOOL DeleteSelectedCell() { return DeleteSelectedButton(); }

	BOOL MoveButton(int nBtn, int nRows);
	BOOL CanMoveButton(int nBtn, int nRows) const;
	void PopulateList();

};

/////////////////////////////////////////////////////////////////////////////

#endif // !defined(AFX_TDLTOOLBARBUTTONLISTCTRL_H__EC516D86_028E_4C45_B46C_CCEA9E27AA76__INCLUDED_)
