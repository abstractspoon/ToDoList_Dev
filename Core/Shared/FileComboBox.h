#pragma once

//////////////////////////////////////////////////////////////////////////

#include "autocombobox.h"
#include "fileedit.h"
#include "iconcache.h"

//////////////////////////////////////////////////////////////////////////

class CFileComboBox : public CAutoComboBox
{
	DECLARE_DYNAMIC(CFileComboBox)
		
public:
	CFileComboBox(int nEditStyle = 0, LPCTSTR szFilter = FILTER_ALLFILES);
	virtual ~CFileComboBox();

	void EnableEditStyle(int nStyle, BOOL bEnable = TRUE);
	void SetCurrentFolder(LPCTSTR szFolder) { m_fileEdit.SetCurrentFolder(szFolder); }
	CString GetCurrentFolder() const { return m_fileEdit.GetCurrentFolder(); }
	CString GetFirstFile() const;

	void SetReadOnly(BOOL bReadOnly = TRUE);
	void SetDefaultButton(UINT nID) { m_fileEdit.SetDefaultButton(nID); }
	void EnableButtonPadding(BOOL bEnable = TRUE) { m_fileEdit.EnableButtonPadding(bEnable); }

	BOOL DoBrowse();

	int GetFileList(CStringArray& aFiles);
	int SetFileList(const CStringArray& aFiles);
	int AddFile(const CString& sFile) { return AddUniqueItem(sFile); }
	int AddFiles(const CStringArray& aFiles);

	void DDX(CDataExchange* pDX, CStringArray& value);

protected:
	class CMultiFileEdit : public CFileEdit
	{
	public:
		CMultiFileEdit(int nEditStyle, LPCTSTR szFilter);

	protected:
		void HandleBrowseForFile(CEnFileDialog& dlg);
	};
	
protected:
	CMultiFileEdit m_fileEdit;
	CIconCache m_fileIcons;
	BOOL m_bReadOnly;

protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual int OnToolHitTest(CPoint point, TOOLINFO* pTI) const;

protected:
	afx_msg LRESULT OnFileEditBrowseChange(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnFileEditGetFileIcon(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnFileEditGetFileTooltip(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnFileEditDisplayFile(WPARAM wp, LPARAM lp);

	afx_msg BOOL OnSelChange();
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()

	// pseudo message handlers
	LRESULT OnEditboxMessage(UINT msg, WPARAM wp, LPARAM lp);
	LRESULT OnListboxMessage(UINT msg, WPARAM wp, LPARAM lp);

protected:
	virtual void DrawItemText(CDC& dc, const CRect& rect, int nItem, UINT nItemState,
						DWORD dwItemData, const CString& sItem, BOOL bList, COLORREF crText);	
	virtual int GetExtraListboxWidth() const;
	virtual int CalcMinItemHeight(BOOL bList) const;
	virtual int GetMaxDropWidth() const;
	virtual UINT GetEllipsisStyle() const { return DT_PATH_ELLIPSIS; }
	virtual void HandleReturnKey();
	virtual BOOL DeleteLBItem(int nItem);
	virtual void OnSubclassChild(HWND hwndChild);

};


