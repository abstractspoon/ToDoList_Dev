
using System;
using System.Collections.Generic;
using System.Text;
using System.Windows.Forms;
using System.Web.UI;
using Abstractspoon.Tdl.PluginHelpers;

namespace HTMLReportExporter
{
	[System.ComponentModel.DesignerCategory("")]
	public class HTMLReportExporterCore
	{
		// --------------------------------------------------------------------------------------

		private Translator m_Trans;
		private String m_TypeId;
		private IntPtr m_HwndNotify;

		private HtmlReportTemplate m_Template;

		// --------------------------------------------------------------------------------------

		public HTMLReportExporterCore(String typeId, Translator trans, IntPtr hwndNotify)
		{
			m_TypeId = typeId;
			m_Trans = trans;
			m_HwndNotify = hwndNotify;
		}

		protected bool InitConsts(TaskList tasks, 
								  string reportTitle, 
								  string reportDate, 
								  string destFilePath, 
								  bool silent, 
								  bool printing, 
								  Preferences prefs, 
								  string sKey)
		{
			if (silent)
			{
				var lastTemplate = prefs.GetProfileString(sKey, "LastOpenTemplate", "");

				m_Template = new HtmlReportTemplate(lastTemplate);
			}
			else
			{
				using (var dialog = new HtmlReportTemplateForm(m_TypeId, 
															   m_Trans, 
															   tasks, 
															   reportTitle, 
															   reportDate, 
															   printing, 
															   prefs, 
															   sKey))
				{
					if (!silent)
					{
						dialog.HelpRequested += (s, e) => OnHelpRequested(s, e);

						var res = dialog.ShowDialog();
						
						dialog.HelpRequested -= (s, e) => OnHelpRequested(s, e);
						
						if (res != DialogResult.OK)
							return false;
					}

					m_Template = dialog.ReportTemplate;
				}
			}

			return m_Template.HasContents();
		}


		private void OnHelpRequested(object sender, HelpEventArgs e)
		{
			var parent = new ParentNotify(m_HwndNotify);
			parent.NotifyDoHelp(m_TypeId);

			e.Handled = true; // always
		}

		public bool Export(TaskList srcTasks, string sDestFilePath, bool silent, bool printing, Preferences prefs, string sKey)
		{
			var tasklists = new List<TaskList>() { srcTasks };

			return ExportTasklists(tasklists, 
								   srcTasks.GetReportTitle(), 
								   srcTasks.GetReportDate(), 
								   sDestFilePath, 
								   silent, 
								   printing, 
								   prefs, 
								   sKey);
		}

		public bool Export(MultiTaskList srcTasks, string sDestFilePath, bool silent, bool printing, Preferences prefs, string sKey)
		{
			var tasklists = srcTasks.GetTaskLists();

			return ExportTasklists(tasklists, 
								   srcTasks.GetReportTitle(), 
								   srcTasks.GetReportDate(), 
								   sDestFilePath, 
								   silent, 
								   printing, 
								   prefs, 
								   sKey);
		}

		public bool ExportTasklists(IList<TaskList> tasklists, 
									string reportTitle, 
									string reportDate, 
									string destFilePath,
									bool silent, 
									bool printing, 
									Preferences prefs, 
									string sKey)
		{
			if (!InitConsts(tasklists[0], reportTitle, reportDate, destFilePath, silent, printing, prefs, sKey))
				return false;

			var report = new HtmlReportBuilder(m_Trans, prefs, m_Template, reportTitle, reportDate, false, printing);

			return report.BuildReport(tasklists, destFilePath);
		}
	}
}

