// PluginHelpers.cpp : Defines the exported functions for the DLL application.
//

#include "stdafx.h"
#include "resource.h"
#include "HelpButton.h"
#include "Win32.h"
#include "UIExtension.h"
//#include "DPIScaling.h"

#include <Shared\GraphicsMisc.h>

////////////////////////////////////////////////////////////////////////////////////////////////

using namespace System::Windows::Forms;

using namespace Abstractspoon::Tdl::PluginHelpers;

////////////////////////////////////////////////////////////////////////////////////////////////

const int ButtonSize = /*DPIScaling::Scale*/(23);
const int IconSize = 16;

////////////////////////////////////////////////////////////////////////////////////////////////

HelpButton::HelpButton()
	:
	m_HwndNotify(IntPtr::Zero),
	m_HelpId(String::Empty),
	m_hIcon(Win32::LoadHIcon(L"PluginHelpers.dll", IDI_HELP, IconSize, true))
{
	Size = Drawing::Size(ButtonSize, ButtonSize);
}

IntPtr HelpButton::NotifyWnd::get()
{
	return m_HwndNotify;
}

void HelpButton::NotifyWnd::set(IntPtr hwnd)
{
	m_HwndNotify = hwnd;
}

String^ HelpButton::HelpId::get()
{
	return m_HelpId;
}

void HelpButton::HelpId::set(String^ helpId)
{
	m_HelpId = helpId;
}

void HelpButton::OnPaint(System::Windows::Forms::PaintEventArgs^ e)
{
	Button::OnPaint(e);

	HDC hDC = Win32::GetHdc(e->Graphics->GetHdc());
	CDC* pDC = CDC::FromHandle(hDC);

	CRect rButton(ClientRectangle.Left, ClientRectangle.Top, ClientRectangle.Right, ClientRectangle.Bottom);
	GraphicsMisc::DrawCentred(pDC, m_hIcon, rButton);

	e->Graphics->ReleaseHdc();
}

void HelpButton::OnClick(System::EventArgs^ e)
{
	if ((m_HwndNotify != IntPtr::Zero) && !String::IsNullOrEmpty(m_HelpId))
	{
		auto parent = gcnew UIExtension::ParentNotify(m_HwndNotify);
		parent->NotifyDoHelp(m_HelpId);
	}
}
