using System;
using System.Windows.Forms;
using System.IO;

using Abstractspoon.Tdl.PluginHelpers;

namespace WordCloudUIExtension
{
	public partial class EditIgnoreListDlg : Form
	{
		private string m_FilePath;

		// ----------------------------------------------------
		
		public EditIgnoreListDlg(Translator trans, string filePath)
		{
			m_FilePath = filePath;

			InitializeComponent();

			IgnoredWords.Text = File.ReadAllText(filePath);
			IgnoredWords.SelectionStart = IgnoredWords.TextLength;

			trans.Translate(this);
			FormsUtil.SetFont(this, UIExtension.ControlFont());
		}

		public new DialogResult ShowDialog()
		{
			var res = base.ShowDialog();
			
			if (res == DialogResult.OK)
				File.WriteAllText(m_FilePath, IgnoredWords.Text);

			return res;
		}
	}
}
