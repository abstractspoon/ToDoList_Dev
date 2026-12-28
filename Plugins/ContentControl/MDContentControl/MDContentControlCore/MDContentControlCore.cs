
using System;
using System.Windows.Forms;
using System.Runtime.InteropServices;

using Abstractspoon.Tdl.PluginHelpers;

namespace MDContentControl
{
	[System.ComponentModel.DesignerCategory("")]
    public class MDContentControlCore : MDContentControlForm, IContentControlWnd
    {
        private IntPtr m_HwndParent;
		private String m_TypeId;
		private int m_PrevSplitPos = -1;

		// ITDLContentControl ------------------------------------------------------------------

		public MDContentControlCore(String typeId, IntPtr hwndParent, Translator trans) : base(trans)
        {
            m_HwndParent = hwndParent;
			m_TypeId = typeId;

			HelpRequested += (s, e) => { OnHelpRequested(s, e); };

			InputTextChanged += (s, e) =>
			{
				ContentControlWnd.ParentNotify notify = new ContentControlWnd.ParentNotify(m_HwndParent);
				notify.NotifyChange();
			};

			InputLostFocus += (s, e) =>
			{
				ContentControlWnd.ParentNotify notify = new ContentControlWnd.ParentNotify(m_HwndParent);
				notify.NotifyKillFocus();
			};

			SpellCheckInputText += (s, e) =>
			{
				ContentControlWnd.ParentNotify notify = new ContentControlWnd.ParentNotify(m_HwndParent);
				notify.NotifyWantSpellcheck();
			};

			NeedLinkTooltip += (s, e) =>
			{
				var tooltip = ContentControlWnd.HandleNeedLinkTooltip(e.linkUri, m_HwndParent, Handle);

				if (!string.IsNullOrEmpty(tooltip))
					tooltip = (tooltip + "\n");

				e.tooltip = (tooltip + Trans.Translate("'CTRL + click' to follow link", Translator.Type.ToolTip));
			};

			Trans.Translate(ContextMenu.Items, true);
		}

		// ITDLContentControl ------------------------------------------------------------------

		public Byte[] GetContent()
        {
            return System.Text.Encoding.Unicode.GetBytes(InputText);
        }

        public bool SetContent(Byte[] content, bool bResetSelection)
        {
			InputText = System.Text.Encoding.Unicode.GetString(content);
            return true;
        }

        // text content if supported. return false if not supported
        public String GetTextContent()
        {
			return OutputText;
		}

        public bool SetTextContent(String content, bool bResetSelection)
        {
			InputText = content;
            return true;
        }

		public bool ProcessMessage(IntPtr hwnd, UInt32 message, UInt32 wParam, UInt32 lParam, UInt32 time, Int32 xPos, Int32 yPos)
        {
			const int WM_KEYDOWN = 0x0100;
			const int WM_SYSKEYDOWN = 0x0104;

			switch (message)
			{
			case WM_KEYDOWN:
			case WM_SYSKEYDOWN:
				return ProcessMenuShortcut(wParam);
			}

			return false;
        }

		public new bool Undo()
        {
			return base.Undo();
        }

        public new bool Redo()
        {
			return base.Redo();
		}

		public void SetUITheme(UITheme theme)
        {
			SplitBarColor = theme.GetAppDrawingColor(UITheme.AppColor.AppBackDark);
		}

        public void SetReadOnly(bool bReadOnly)
        {
			ReadOnly = bReadOnly;
        }

        public void SavePreferences(Preferences prefs, String key)
        {
			prefs.WriteProfileInt(key, "SplitPos", SplitPos);
			prefs.WriteProfileBool(key, "WordWrap", WordWrap);
		}

        public void LoadPreferences(Preferences prefs, String key, bool appOnly)
        {
			IncludeSourceUrlWhenPasting = prefs.GetProfileBool("Preferences", "IncludeWebLinksInCommentsPaste", true);

			var fontName = prefs.GetProfileString("Preferences", "HtmlFont", "Verdana");
			var htmlSize = prefs.GetProfileInt("Preferences", "HtmlFontSize", 2);
			int pointSize = MSDN.Html.Editor.HtmlFontConversion.PointsFromHtml(htmlSize);

			SetPreviewFont(fontName, pointSize);
			
			if (!appOnly)
			{
				m_PrevSplitPos = prefs.GetProfileInt(key, "SplitPos", ClientSize.Height / 2);
				WordWrap = prefs.GetProfileBool(key, "WordWrap", true);
			}
		}

		public void SetContentFont(String fontName, int pointSize)
		{
			SetInputFont(fontName, pointSize);
		}

		// --------------------------------------------------------------------

		protected void OnHelpRequested(object sender, HelpEventArgs e)
		{
			var parent = new ContentControlWnd.ParentNotify(m_HwndParent);
			parent.NotifyDoHelp(m_TypeId);

			e.Handled = true; // Always
		}

		protected override void OnResize(System.EventArgs e)
        {
            base.OnResize(e);

			if ((m_PrevSplitPos >= 0) && SetSplitPos(m_PrevSplitPos))
				m_PrevSplitPos = -1;
			
            Win32.RemoveClientEdge(Handle);
		}


    }
}
