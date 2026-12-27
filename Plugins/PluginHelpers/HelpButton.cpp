// PluginHelpers.cpp : Defines the exported functions for the DLL application.
//

#include "stdafx.h"
#include "resource.h"
#include "HelpButton.h"
#include "Win32.h"
#include "DPIScaling.h"

#include <Shared\GraphicsMisc.h>

////////////////////////////////////////////////////////////////////////////////////////////////

using namespace System::Windows::Forms;

using namespace Abstractspoon::Tdl::PluginHelpers;

////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////

HelpButton::HelpButton()
	:
	m_hIcon(NULL),
	m_Tooltip(nullptr)
{
	InitializeComponent(Drawing::Rectangle::Empty, false, true);
}

HelpButton::HelpButton(Drawing::Rectangle parentClientRect, bool top, bool left)
	:
	m_hIcon(NULL),
	m_Tooltip(nullptr)
{
	InitializeComponent(parentClientRect, top, left);
}

void HelpButton::InitializeComponent(Drawing::Rectangle parentClientRect, bool top, bool left)
{
	SuspendLayout();

	m_hIcon = Win32::LoadHIcon(L"PluginHelpers.dll", IDI_HELP, 16, true);

	m_Tooltip = gcnew ToolTip();
	m_Tooltip->SetToolTip(this, "Online Help");

	if (!parentClientRect.IsEmpty)
	{
		const int ButtonSize = DPIScaling::Scale(23);
		const int Margin = DPIScaling::Scale(10);

		Size = Drawing::Size(ButtonSize, ButtonSize);

		parentClientRect.Inflate(-Margin, -Margin);
		auto location = Drawing::Point(parentClientRect.Top, parentClientRect.Left);

		if (!top)
			location.Y = (parentClientRect.Bottom - ButtonSize);

		if (!left)
			location.X = (parentClientRect.Right - ButtonSize);

		Location = location;
	}

	Anchor = ((top ? AnchorStyles::Top : AnchorStyles::Bottom) | (left ? AnchorStyles::Left : AnchorStyles::Right));

	ResumeLayout();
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
	Button::OnHelpRequested(gcnew HelpEventArgs(MousePosition));
}

void HelpButton::Translate(Translator^ trans)
{
	m_Tooltip->SetToolTip(this, trans->Translate("Online Help", Translator::Type::ToolTip));
}
