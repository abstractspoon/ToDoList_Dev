#pragma once

////////////////////////////////////////////////////////////////////////////////////////////////

#include "FormsUtil.h"
#include "HelpButton.h"

////////////////////////////////////////////////////////////////////////////////////////////////

using namespace System;

////////////////////////////////////////////////////////////////////////////////////////////////

namespace Abstractspoon
{
	namespace Tdl
	{
		namespace PluginHelpers
		{
			public ref class PreferencesFormBase : Windows::Forms::Form
			{
			public:
				PreferencesFormBase(); // For Designer
				PreferencesFormBase(IntPtr hwndNotify, String^ helpId);

			protected:
				PanelEx^ m_Panel;

			private:
				Windows::Forms::Button^ m_Cancel;
				Windows::Forms::Button^ m_OK;
				Windows::Forms::Label^  m_Error;

				Drawing::Size m_PrevClient;
				Abstractspoon::Tdl::PluginHelpers::HelpButton^ m_Help;

			protected:
				virtual void OnPaint(Windows::Forms::PaintEventArgs^ e) override;
				virtual void OnSizeChanged(EventArgs^ e) override;

			private:
				void InitializeComponent(IntPtr hwndNotify, String^ helpId);

			protected:
				void EnableOK(bool enable);
				void SetErrorText(String^ text) { m_Error->Text = text; }
			};
		}
	}
}
