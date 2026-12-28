
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Windows.Forms;

using Abstractspoon.Tdl.PluginHelpers;

///////////////////////////////////////////////////////////////////////

namespace TodoTxtImpExp
{
	using PriorityMapping = Dictionary<string, byte>;

       // ----------------------------------------------------------

	[System.ComponentModel.DesignerCategory("")]

    public class TodoTxtImporter
    {
		private Translator m_Trans;
		private IntPtr m_HwndNotify;
		private string m_TypeId;

        // ----------------------------------------------------------

		public TodoTxtImporter(string typeId, Translator trans, IntPtr hwndNotify)
		{
			m_Trans = trans;
			m_HwndNotify = hwndNotify;
			m_TypeId = typeId;
		}

		public bool Import(string srcFilePath, TaskList destTaskFile, bool silent, Preferences prefs, string prefKey)
        {
			var options = new TodoTxtImporterOptionsForm(destTaskFile, m_Trans);

			options.HelpRequested += (s, e) => OnHelpRequested(s, e);

			var res = options.ShowDialog(prefs, prefKey);

			options.HelpRequested -= (s, e) => OnHelpRequested(s, e);

			if (res != DialogResult.OK)
				return false;
			
			try
			{
				if (options.ImportProjectsToCustom)
					destTaskFile.AddCustomListAttribute(options.ImportProjectsToCustomId, "Projects", "Projects");

				if (options.ImportContextsToCustom)
					destTaskFile.AddCustomListAttribute(options.ImportContextsToCustomId, "Contexts", "Contexts");

				var srcTasks = new ToDoLib.TaskList(srcFilePath);
				var priorityMap = CreatePriorityMapping(srcTasks);

				// Process the tasks
				foreach (var srcTask in srcTasks.Tasks)
				{
					Task destTask = destTaskFile.NewTask(srcTask.Body);
					ImportTaskAttributes(srcTask, destTask, options, priorityMap);
				}
			}
			catch (Exception /*e*/)
			{
				return false;
			}

			return true;
        }

		private void OnHelpRequested(object sender, HelpEventArgs e)
		{
			var parent = new ParentNotify(m_HwndNotify);
			parent.NotifyDoHelp(m_TypeId);

			e.Handled = true; // always
		}

		private PriorityMapping CreatePriorityMapping(ToDoLib.TaskList srcTasks)
		{
			var priorityMap = new PriorityMapping();

			for (int i = 0; i < 26; i++)
				priorityMap.Add(string.Format("({0})", (char)('A' + i)), (byte)Math.Max((10 - i), 0));

			return priorityMap;
		}

        protected bool ImportTaskAttributes(ToDoLib.Task srcTask, Task destTask,
											TodoTxtImporterOptionsForm options, PriorityMapping priorityMap)
        {
			// Dates
			DateTime date;

			if (DateTime.TryParse(srcTask.DueDate, out date))
				destTask.SetDueDate(date);

			if (DateTime.TryParse(srcTask.CompletedDate, out date))
				destTask.SetDoneDate(date);

			if (DateTime.TryParse(srcTask.CreationDate, out date))
				destTask.SetCreationDate(date);

			if (DateTime.TryParse(srcTask.ThresholdDate, out date))
				destTask.SetStartDate(date);

			// Contexts
			var contexts = srcTask.Contexts.ConvertAll(context => context.Substring(1));

			if (options.ImportContextsToCustom)
			{
				destTask.SetCustomAttributeValue(options.ImportContextsToCustomId, string.Join("\n", contexts));
			}
			else
			{
				foreach (var context in contexts)
				{
					if (options.ImportContextsToCategory)
						destTask.AddCategory(context);
					else
						destTask.AddTag(context);
				}
			}

			// Projects
			var projects = srcTask.Projects.ConvertAll(project => project.Substring(1));

			if (options.ImportProjectsToCustom)
			{
				destTask.SetCustomAttributeValue(options.ImportProjectsToCustomId, string.Join("\n", projects));
			}
			else
			{
				foreach (var project in projects)
				{
					if (options.ImportProjectsToCategory)
						destTask.AddCategory(project);
					else
						destTask.AddTag(project);
				}
			}

			// Priority
			byte priority;

			if (priorityMap.TryGetValue(srcTask.Priority, out priority))
				destTask.SetPriority(priority);

			return true;
        }

        // ----------------------------------------------------------
    }
}
