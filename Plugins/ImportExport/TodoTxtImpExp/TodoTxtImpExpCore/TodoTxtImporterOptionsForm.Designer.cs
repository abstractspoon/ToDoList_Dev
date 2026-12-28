namespace TodoTxtImpExp
{
	partial class TodoTxtImporterOptionsForm
	{
		/// <summary>
		/// Required designer variable.
		/// </summary>
		private System.ComponentModel.IContainer components = null;

		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		protected override void Dispose(bool disposing)
		{
			if (disposing && (components != null))
			{
				components.Dispose();
			}
			base.Dispose(disposing);
		}

		#region Windows Form Designer generated code

		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		private void InitializeComponent()
		{
			this.btnOK = new System.Windows.Forms.Button();
			this.btnCancel = new System.Windows.Forms.Button();
			this.label3 = new System.Windows.Forms.Label();
			this.label2 = new System.Windows.Forms.Label();
			this.m_ProjectsAttribCombo = new TodoTxtImpExp.TodoTxtImporterAttributeComboBox();
			this.m_ContextsAttribCombo = new TodoTxtImpExp.TodoTxtImporterAttributeComboBox();
			this.btnHelp = new Abstractspoon.Tdl.PluginHelpers.HelpButton();
			this.SuspendLayout();
			// 
			// btnOK
			// 
			this.btnOK.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
			this.btnOK.DialogResult = System.Windows.Forms.DialogResult.OK;
			this.btnOK.Location = new System.Drawing.Point(166, 86);
			this.btnOK.Name = "btnOK";
			this.btnOK.Size = new System.Drawing.Size(75, 23);
			this.btnOK.TabIndex = 4;
			this.btnOK.Text = "OK";
			this.btnOK.UseVisualStyleBackColor = true;
			// 
			// btnCancel
			// 
			this.btnCancel.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
			this.btnCancel.DialogResult = System.Windows.Forms.DialogResult.Cancel;
			this.btnCancel.Location = new System.Drawing.Point(247, 86);
			this.btnCancel.Name = "btnCancel";
			this.btnCancel.Size = new System.Drawing.Size(75, 23);
			this.btnCancel.TabIndex = 5;
			this.btnCancel.Text = "Cancel";
			this.btnCancel.UseVisualStyleBackColor = true;
			// 
			// label3
			// 
			this.label3.AutoSize = true;
			this.label3.ForeColor = System.Drawing.SystemColors.WindowText;
			this.label3.Location = new System.Drawing.Point(9, 49);
			this.label3.Name = "label3";
			this.label3.Size = new System.Drawing.Size(96, 13);
			this.label3.TabIndex = 2;
			this.label3.Text = "Import \'Contexts\' to";
			// 
			// label2
			// 
			this.label2.AutoSize = true;
			this.label2.ForeColor = System.Drawing.SystemColors.WindowText;
			this.label2.Location = new System.Drawing.Point(9, 16);
			this.label2.Name = "label2";
			this.label2.Size = new System.Drawing.Size(93, 13);
			this.label2.TabIndex = 0;
			this.label2.Text = "Import \'Projects\' to";
			// 
			// m_ProjectsAttribCombo
			// 
			this.m_ProjectsAttribCombo.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left) 
            | System.Windows.Forms.AnchorStyles.Right)));
			this.m_ProjectsAttribCombo.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
			this.m_ProjectsAttribCombo.FormattingEnabled = true;
			this.m_ProjectsAttribCombo.Location = new System.Drawing.Point(163, 13);
			this.m_ProjectsAttribCombo.Name = "m_ProjectsAttribCombo";
			this.m_ProjectsAttribCombo.Size = new System.Drawing.Size(158, 21);
			this.m_ProjectsAttribCombo.TabIndex = 1;
			// 
			// m_ContextsAttribCombo
			// 
			this.m_ContextsAttribCombo.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left) 
            | System.Windows.Forms.AnchorStyles.Right)));
			this.m_ContextsAttribCombo.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
			this.m_ContextsAttribCombo.FormattingEnabled = true;
			this.m_ContextsAttribCombo.Location = new System.Drawing.Point(163, 46);
			this.m_ContextsAttribCombo.Name = "m_ContextsAttribCombo";
			this.m_ContextsAttribCombo.Size = new System.Drawing.Size(158, 21);
			this.m_ContextsAttribCombo.TabIndex = 3;
			// 
			// btnHelp
			// 
			this.btnHelp.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Left)));
			this.btnHelp.Location = new System.Drawing.Point(12, 86);
			this.btnHelp.Name = "btnHelp";
			this.btnHelp.Size = new System.Drawing.Size(24, 23);
			this.btnHelp.TabIndex = 7;
			this.btnHelp.UseVisualStyleBackColor = true;
			// 
			// TodoTxtImporterOptionsForm
			// 
			this.AcceptButton = this.btnOK;
			this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(334, 121);
			this.Controls.Add(this.btnHelp);
			this.Controls.Add(this.label2);
			this.Controls.Add(this.m_ProjectsAttribCombo);
			this.Controls.Add(this.label3);
			this.Controls.Add(this.m_ContextsAttribCombo);
			this.Controls.Add(this.btnOK);
			this.Controls.Add(this.btnCancel);
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedDialog;
			this.Icon = global::TodoTxtImpExp.Properties.Resources.TodoTxt;
			this.Name = "TodoTxtImporterOptionsForm";
			this.ShowInTaskbar = false;
			this.StartPosition = System.Windows.Forms.FormStartPosition.CenterParent;
			this.Text = "todo.txt Importer Options";
			this.ResumeLayout(false);
			this.PerformLayout();

		}

		#endregion

		private TodoTxtImporterAttributeComboBox m_ContextsAttribCombo;
		private TodoTxtImporterAttributeComboBox m_ProjectsAttribCombo;
		private System.Windows.Forms.Button btnOK;
		private System.Windows.Forms.Button btnCancel;
		private System.Windows.Forms.Label label3;
		private System.Windows.Forms.Label label2;
		private Abstractspoon.Tdl.PluginHelpers.HelpButton btnHelp;
	}
}