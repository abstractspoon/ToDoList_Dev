#pragma once

////////////////////////////////////////////////////////////////////////////////////////////////

using namespace System;

////////////////////////////////////////////////////////////////////////////////////////////////

namespace Abstractspoon
{
	namespace Tdl
	{
		namespace PluginHelpers
		{	
			public ref class HelpButton : public Windows::Forms::Button
			{
			public:
				HelpButton();

				property IntPtr NotifyWnd { IntPtr get(); void set(IntPtr hwnd); }
				property String^ HelpId { String^ get(); void set(String^ helpId); }

			protected:
				virtual void OnPaint(System::Windows::Forms::PaintEventArgs^ e) override;
				virtual void OnClick(System::EventArgs^ e) override;

			protected:
				HICON m_hIcon;
				IntPtr m_HwndNotify;
				String^ m_HelpId;
			};
		}
	}
}