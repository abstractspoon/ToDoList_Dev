
#include "stdafx.h"
#include "PreferencesFormBase.h"
#include "ColorUtil.h"
#include "HelpButton.h"
#include "DPIScaling.h"

////////////////////////////////////////////////////////////////////////////////////////////////

using namespace System::Diagnostics;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::IO;

using namespace Abstractspoon::Tdl::PluginHelpers;
using namespace Abstractspoon::Tdl::PluginHelpers::ColorUtil;

////////////////////////////////////////////////////////////////////////////////////////////////

PreferencesFormBase::PreferencesFormBase()
	: 
	m_OK(nullptr), 
	m_Cancel(nullptr), 
	m_Panel(nullptr),
	m_Error(nullptr),
	m_Help(nullptr)
{
}

void PreferencesFormBase::InitializeComponent(Drawing::Size clientSize, IntPtr hwndNotify, String^ helpId)
{
	SuspendLayout();

	// 	ClientSize = System::Drawing::Size(361, 264);


	// m_Panel
	m_Panel = gcnew PanelEx();
	m_Panel->Anchor = (AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Bottom | AnchorStyles::Right);
	m_Panel->AutoScroll = true;
	m_Panel->BackColor = System::Drawing::SystemColors::Window;
	m_Panel->Location = System::Drawing::Point(10, 13);
	m_Panel->Name = "m_Panel";
	//m_Panel->Size = System::Drawing::Size(337, 207);
	m_Panel->Size = System::Drawing::Size(clientSize.Width - 20, clientSize.Height - 57);
	m_Panel->TabIndex = 0;

	// m_Help
	m_Help = gcnew Abstractspoon::Tdl::PluginHelpers::HelpButton(hwndNotify, helpId);
	m_Help->Anchor = (AnchorStyles::Bottom | AnchorStyles::Left);
//	m_Help->Location = System::Drawing::Point(10, 231);
	m_Help->Location = System::Drawing::Point(10, clientSize.Height - 33);
	m_Help->Name = "m_Help";
	m_Help->Size = System::Drawing::Size(23, 23);
	m_Help->TabIndex = 51;
	m_Help->Text = "";
	m_Help->UseVisualStyleBackColor = true;

	// m_OK
	m_OK = gcnew Button();
	m_OK->Anchor = (AnchorStyles::Bottom | AnchorStyles::Right);
	m_OK->DialogResult = Windows::Forms::DialogResult::OK;
//	m_OK->Location = System::Drawing::Point(195, 231);
	m_OK->Location = System::Drawing::Point(clientSize.Width - 166, clientSize.Height - 33);
	m_OK->Name = "m_OK";
	m_OK->Size = System::Drawing::Size(75, 23);
	m_OK->TabIndex = 50;
	m_OK->Text = "OK";
	m_OK->UseVisualStyleBackColor = true;

	// m_Cancel
	m_Cancel = gcnew Button();
	m_Cancel->Anchor = (AnchorStyles::Bottom | AnchorStyles::Right);
	m_Cancel->DialogResult = Windows::Forms::DialogResult::Cancel;
//	m_Cancel->Location = System::Drawing::Point(276, 231);
	m_Cancel->Location = System::Drawing::Point(clientSize.Width - 85, clientSize.Height - 33);
	m_Cancel->Name = "m_Cancel";
	m_Cancel->Size = System::Drawing::Size(75, 23);
	m_Cancel->TabIndex = 51;
	m_Cancel->Text = "Cancel";
	m_Cancel->UseVisualStyleBackColor = true;

	// m_Error
	m_Error = gcnew Label();
	m_Error->Anchor = (AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right);
	m_Error->ForeColor = DrawingColor::GetErrorLabelTextColor(BackColor);
// 	m_Error->Location = System::Drawing::Point(36, 221);
	m_Error->Location = System::Drawing::Point(36, clientSize.Height - 43);
	m_Error->Name = "m_Error";
// 	m_Error->Size = System::Drawing::Size(153, 38);
	m_Error->Size = System::Drawing::Size(clientSize.Height - 208, 38);
	m_Error->TabIndex = 52;
	m_Error->Text = "";
	m_Error->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
	m_Error->Visible = false;

	// PreferencesFormBase
	AcceptButton = m_OK;
	AutoScaleDimensions = System::Drawing::SizeF(6.f, 13.f);
	AutoScaleMode = Windows::Forms::AutoScaleMode::Font;
	CancelButton = m_Cancel;
	ClientSize = clientSize;
	Controls->Add(m_Panel);
	Controls->Add(m_Help);
	Controls->Add(m_Error);
	Controls->Add(m_OK);
	Controls->Add(m_Cancel);
	//FormBorderStyle = Windows::Forms::FormBorderStyle::FixedDialog;
	MaximizeBox = false;
	MinimizeBox = false;
	Name = "PreferencesFormBase";
	ShowInTaskbar = false;
	StartPosition = FormStartPosition::CenterParent;
	Text = "PreferencesFormBase";

	m_PrevClient = ClientSize;

	ResumeLayout(false);
}

void PreferencesFormBase::OnPaint(PaintEventArgs^ e)
{
	Form::OnPaint(e);

	// Draw a border around the panel
	auto penColor = Color::FromArgb(160, 160, 160); // To Match app
	auto rect = m_Panel->Bounds;

	rect.X--;
	rect.Width++;
	rect.Y--;
	rect.Height++;
	
	e->Graphics->DrawRectangle(gcnew Pen(penColor), rect);
}

void PreferencesFormBase::OnSizeChanged(EventArgs^ e)
{
	Form::OnSizeChanged(e);

/*
	const int margin = DPIScaling::Scale(10);
	const int borders = 2;

	// Reposition controls
//	if (m_PrevClient != Drawing::Size::Empty)
	if (Controls->Count > 0)
	{
		// Offset private controls first
// 		auto offset = (ClientSize - m_PrevClient);
		auto client = ClientRectangle;

		if (DPIScaling::WantScaling())
			client.Height -= DPIScaling::Scale(16);

		m_Help->Location = Drawing::Point((client.Left + margin), (client.Bottom - margin - m_Help->Height));

		m_Cancel->Location = Drawing::Point((client.Right - margin - m_Cancel->Width), (client.Bottom - margin - m_Cancel->Height));
		m_OK->Location = Drawing::Point((m_Cancel->Location.X - margin - m_OK->Width), (client.Bottom - margin - m_OK->Height));

		m_Error->Location = Drawing::Point((m_Help->Right + margin), (m_Help->Top - (margin / 2)));
		m_Error->Size = Drawing::Size((m_OK->Left - m_Help->Right - (2 * margin)), (client.Bottom - m_Error->Top - (margin / 2)));

		// Because m_Panel is not private, the Winforms designer will 
		// assign a size to it whenever the derived class is modified.
		// Since this will mess up our positioning here, we explicitly 
		// calculate its size and position instead.
		const int borders = 2;

		m_Panel->Location = Drawing::Point(margin + borders, margin + borders);
		m_Panel->Size = Drawing::Size((client.Width - (margin * 2) - (borders * 2)),
									  (client.Height - m_Help->Height - (margin * 3) - (borders * 2)));
	}

	m_PrevClient = ClientSize;
*/
	Invalidate(false);
}

void PreferencesFormBase::EnableOK(bool enable)
{
	m_Error->Visible = !enable;
	m_OK->Enabled = enable;
}
