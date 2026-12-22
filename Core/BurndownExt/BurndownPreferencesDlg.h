#if !defined(AFX_BURNDOWNPREFERENCESDLG_H__4BEDF571_7002_4C0D_B355_1334515CA1F9__INCLUDED_)
#define AFX_BURNDOWNPREFERENCESDLG_H__4BEDF571_7002_4C0D_B355_1334515CA1F9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////

#include "BurndownGraphColorListCtrl.h"

#include "..\Shared\preferencesbase.h"
#include "..\Shared\colorbutton.h"

/////////////////////////////////////////////////////////////////////////////

class CBurndownChart;

class IPreferences;

/////////////////////////////////////////////////////////////////////////////
// CBurndownPreferencesPage dialog

class CBurndownPreferencesPage : public CPreferencesPageBase
{
// Construction
public:
	CBurndownPreferencesPage(const CGraphsMap& mapGraphs, CWnd* pParent = NULL);

	void SavePreferences(IPreferences* pPrefs, LPCTSTR szKey) const;
	void LoadPreferences(const IPreferences* pPrefs, LPCTSTR szKey);

	const CGraphColorMap& GetGraphColors() const { return m_lcGraphColors.GetGraphColors(); }
	BOOL GetShowEmptyFrequencyValues() const { return m_bShowEmptyFrequencyValues; }

	void SetActiveGraph(BURNDOWN_GRAPH nGraph) { m_nActiveGraph = nGraph; }

protected:
	BOOL	m_bShowEmptyFrequencyValues;
	CBurndownGraphColorListCtrl	m_lcGraphColors;
	CColourButton m_btnTodayColor;

	const CGraphsMap& m_mapGraphs;
	BURNDOWN_GRAPH m_nActiveGraph;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual void OnOK();

protected:
	afx_msg void OnSize(UINT nType, int cx, int cy);

	DECLARE_MESSAGE_MAP()

};

/////////////////////////////////////////////////////////////////////////////
// CBurndownPreferencesDlg dialog

class CBurndownPreferencesDlg : public CPreferencesDlgBase
{
// Construction
public:
	CBurndownPreferencesDlg(const CGraphsMap& mapGraphs, CWnd* pParent);

	void SavePreferences(IPreferences* pPrefs, LPCTSTR szKey) const { m_page.SavePreferences(pPrefs, szKey); }
	void LoadPreferences(const IPreferences* pPrefs, LPCTSTR szKey) { m_page.LoadPreferences(pPrefs, szKey); }

	const CGraphColorMap& GetGraphColors() const { return m_page.GetGraphColors(); }
	BOOL GetShowEmptyFrequencyValues() const { return m_page.GetShowEmptyFrequencyValues(); }

	int DoModal(BURNDOWN_GRAPH nActiveGraph);

protected:
	CBurndownPreferencesPage m_page;

protected:
	virtual BOOL OnInitDialog();
	virtual void DoHelp() { SendHelpToParent(FALSE); }

protected:
	DECLARE_MESSAGE_MAP()
};

#endif // !defined(AFX_BURNDOWNPREFERENCESDLG_H__4BEDF571_7002_4C0D_B355_1334515CA1F9__INCLUDED_)
