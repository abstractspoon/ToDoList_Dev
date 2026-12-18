using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Windows.Forms;

using Abstractspoon.Tdl.PluginHelpers;
using Abstractspoon.Tdl.PluginHelpers.ColorUtil;

namespace EisenhowerUIExtension
{
	public partial class EisenhowerPreferencesDlg : PreferencesFormBase
	{
		private Translator m_Trans;

		// ---------------------------------------------

		public EisenhowerVariables Variables { get; private set; }
		public EisenhowerMatrices Matrices { get; private set; }

		// ---------------------------------------------

		public EisenhowerPreferencesDlg() // for designer
			:
			base(IntPtr.Zero, string.Empty)
        {
			InitializeComponent();
		}

		public EisenhowerPreferencesDlg(IntPtr hwndHelpNotify, String helpId, Translator trans,
										EisenhowerVariables variables,
										EisenhowerMatrices matrices)
			:
			base(hwndHelpNotify, helpId)
		{
			m_Trans = trans;

			Variables = variables;
			Matrices = matrices;

			InitializeComponent();
			SetErrorText("One or more rows is incomplete");

			m_SetupListCtrl.ChangeEvent += (s, e) => OnMatrixSetupChange(e);

			FormsUtil.SetFont(this, UIExtension.ControlFont());
			m_Trans.Translate(this);
		}

		public new DialogResult ShowDialog()
		{
			// Note: just because we prevent invalid matrices
			// within this dialog, there's no guarantee that
			// they're valid on receipt
			EnableOK(Matrices.Find(f => f.HasNullVar) == null);

			if (base.ShowDialog() == DialogResult.OK)
			{
				// Only return OK if there have been modifications
				var matrices = m_SetupListCtrl.Matrices;

				if (!matrices.Equals(Matrices))
				{
					Matrices = matrices;
					return DialogResult.OK;
				}
			}

			// all else
			return DialogResult.Cancel;
		}

		// ------------------------------------------------------

		protected void OnMatrixSetupChange(EventArgs e)
		{
			EnableOK(m_SetupListCtrl.Matrices.Find(m => m.HasNullVar) == null);
		}

		protected override void OnHandleCreated(EventArgs e)
		{
			base.OnHandleCreated(e);

			m_SetupListCtrl.Initialise(m_Trans, Variables, Matrices);
		}
	}
}


