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
				System::Windows::Forms::Button^ m_Cancel;
				System::Windows::Forms::Button^ m_OK;
				System::Windows::Forms::Label^  m_Error;

				PanelEx^  m_Panel;
				Abstractspoon::Tdl::PluginHelpers::HelpButton^ m_Help;

			protected:
				virtual void OnPaint(Windows::Forms::PaintEventArgs^ e) override;
				virtual void OnSizeChanged(EventArgs^ e) override;

			private:
				void InitializeComponent(IntPtr hwndNotify, String^ helpId);

			protected:
				void EnableOK(bool enable);

			};
		}
	}
}
