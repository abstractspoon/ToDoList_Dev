#pragma once

#include "Translator.h"

////////////////////////////////////////////////////////////////////////////////////////////////

using namespace System;

////////////////////////////////////////////////////////////////////////////////////////////////

namespace Abstractspoon
{
	namespace Tdl
	{
		namespace PluginHelpers
		{	
			public ref class HelpButton : public Windows::Forms::Button, ITranslatable
			{
			public:
				HelpButton();

				virtual void Translate(Translator^ trans);

			protected:
				virtual void OnPaint(System::Windows::Forms::PaintEventArgs^ e) override;
				virtual void OnClick(System::EventArgs^ e) override;

			protected:
				HICON m_hIcon;
				Windows::Forms::ToolTip^ m_Tooltip;
			};
		}
	}
}