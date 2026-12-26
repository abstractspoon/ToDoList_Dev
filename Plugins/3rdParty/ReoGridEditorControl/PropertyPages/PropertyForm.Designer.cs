/*****************************************************************************
 * 
 * ReoGrid - .NET Spreadsheet Control
 * 
 * http://reogrid.net/
 *
 * THIS CODE AND INFORMATION IS PROVIDED "AS IS" WITHOUT WARRANTY OF ANY
 * KIND, EITHER EXPRESSED OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND/OR FITNESS FOR A PARTICULAR
 * PURPOSE.
 *
 * ReoGrid and ReoGridEditor is released under MIT license.
 *
 * Copyright (c) 2012-2016 Jing <lujing at unvell.com>
 * Copyright (c) 2012-2016 unvell.com, all rights reserved.
 * 
 ****************************************************************************/

namespace unvell.ReoGrid.PropertyPages
{
	partial class PropertyForm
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
			this.tabControl1 = new System.Windows.Forms.TabControl();
			this.tabFormat = new System.Windows.Forms.TabPage();
			this.tabAlignment = new System.Windows.Forms.TabPage();
			this.tabBorder = new System.Windows.Forms.TabPage();
			this.tabFill = new System.Windows.Forms.TabPage();
			this.tabProtection = new System.Windows.Forms.TabPage();
			this.btnCancel = new System.Windows.Forms.Button();
			this.btnOK = new System.Windows.Forms.Button();
			this.numberPage = new unvell.ReoGrid.PropertyPages.FormatPage();
			this.alignmentPage1 = new unvell.ReoGrid.Editor.PropertyPages.AlignmentPage();
			this.borderPage = new unvell.ReoGrid.PropertyPages.BorderPropertyPage();
			this.fillPage1 = new unvell.ReoGrid.PropertyPages.FillPage();
			this.protectionPage1 = new unvell.ReoGrid.Editor.PropertyPages.ProtectionPage();
			this.tabControl1.SuspendLayout();
			this.tabFormat.SuspendLayout();
			this.tabAlignment.SuspendLayout();
			this.tabBorder.SuspendLayout();
			this.tabFill.SuspendLayout();
			this.tabProtection.SuspendLayout();
			this.SuspendLayout();
			// 
			// tabControl1
			// 
			this.tabControl1.Anchor = ((System.Windows.Forms.AnchorStyles)((((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Bottom) 
            | System.Windows.Forms.AnchorStyles.Left) 
            | System.Windows.Forms.AnchorStyles.Right)));
			this.tabControl1.Controls.Add(this.tabFormat);
			this.tabControl1.Controls.Add(this.tabAlignment);
			this.tabControl1.Controls.Add(this.tabBorder);
			this.tabControl1.Controls.Add(this.tabFill);
			this.tabControl1.Controls.Add(this.tabProtection);
			this.tabControl1.Location = new System.Drawing.Point(10, 7);
			this.tabControl1.Name = "tabControl1";
			this.tabControl1.SelectedIndex = 0;
			this.tabControl1.Size = new System.Drawing.Size(508, 381);
			this.tabControl1.TabIndex = 0;
			// 
			// tabFormat
			// 
			this.tabFormat.Controls.Add(this.numberPage);
			this.tabFormat.Location = new System.Drawing.Point(4, 22);
			this.tabFormat.Name = "tabFormat";
			this.tabFormat.Size = new System.Drawing.Size(500, 355);
			this.tabFormat.TabIndex = 1;
			this.tabFormat.Text = "Format";
			this.tabFormat.UseVisualStyleBackColor = true;
			// 
			// tabAlignment
			// 
			this.tabAlignment.Controls.Add(this.alignmentPage1);
			this.tabAlignment.Location = new System.Drawing.Point(4, 22);
			this.tabAlignment.Name = "tabAlignment";
			this.tabAlignment.Size = new System.Drawing.Size(500, 355);
			this.tabAlignment.TabIndex = 3;
			this.tabAlignment.Text = "Alignment";
			this.tabAlignment.UseVisualStyleBackColor = true;
			// 
			// tabBorder
			// 
			this.tabBorder.Controls.Add(this.borderPage);
			this.tabBorder.Location = new System.Drawing.Point(4, 22);
			this.tabBorder.Name = "tabBorder";
			this.tabBorder.Size = new System.Drawing.Size(500, 355);
			this.tabBorder.TabIndex = 0;
			this.tabBorder.Text = "Border";
			this.tabBorder.UseVisualStyleBackColor = true;
			// 
			// tabFill
			// 
			this.tabFill.Controls.Add(this.fillPage1);
			this.tabFill.Location = new System.Drawing.Point(4, 22);
			this.tabFill.Name = "tabFill";
			this.tabFill.Padding = new System.Windows.Forms.Padding(3);
			this.tabFill.Size = new System.Drawing.Size(500, 355);
			this.tabFill.TabIndex = 2;
			this.tabFill.Text = "Fill";
			this.tabFill.UseVisualStyleBackColor = true;
			// 
			// tabProtection
			// 
			this.tabProtection.Controls.Add(this.protectionPage1);
			this.tabProtection.Location = new System.Drawing.Point(4, 22);
			this.tabProtection.Name = "tabProtection";
			this.tabProtection.Padding = new System.Windows.Forms.Padding(3);
			this.tabProtection.Size = new System.Drawing.Size(500, 355);
			this.tabProtection.TabIndex = 4;
			this.tabProtection.Text = "Protection";
			this.tabProtection.UseVisualStyleBackColor = true;
			// 
			// btnCancel
			// 
			this.btnCancel.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
			this.btnCancel.DialogResult = System.Windows.Forms.DialogResult.Cancel;
			this.btnCancel.Location = new System.Drawing.Point(437, 396);
			this.btnCancel.Name = "btnCancel";
			this.btnCancel.Size = new System.Drawing.Size(80, 23);
			this.btnCancel.TabIndex = 1;
			this.btnCancel.Text = "Cancel";
			this.btnCancel.UseVisualStyleBackColor = true;
			this.btnCancel.Click += new System.EventHandler(this.btnCancel_Click);
			// 
			// btnOK
			// 
			this.btnOK.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Right)));
			this.btnOK.DialogResult = System.Windows.Forms.DialogResult.OK;
			this.btnOK.Location = new System.Drawing.Point(351, 396);
			this.btnOK.Name = "btnOK";
			this.btnOK.Size = new System.Drawing.Size(80, 23);
			this.btnOK.TabIndex = 1;
			this.btnOK.Text = "OK";
			this.btnOK.UseVisualStyleBackColor = true;
			this.btnOK.Click += new System.EventHandler(this.btnOK_Click);
			// 
			// numberPage
			// 
			this.numberPage.Anchor = ((System.Windows.Forms.AnchorStyles)((((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Bottom) 
            | System.Windows.Forms.AnchorStyles.Left) 
            | System.Windows.Forms.AnchorStyles.Right)));
			this.numberPage.Grid = null;
			this.numberPage.Location = new System.Drawing.Point(0, 0);
			this.numberPage.Name = "numberPage";
			this.numberPage.Size = new System.Drawing.Size(500, 355);
			this.numberPage.TabIndex = 0;
			// 
			// alignmentPage1
			// 
			this.alignmentPage1.Dock = System.Windows.Forms.DockStyle.Fill;
			this.alignmentPage1.Grid = null;
			this.alignmentPage1.Location = new System.Drawing.Point(0, 0);
			this.alignmentPage1.Name = "alignmentPage1";
			this.alignmentPage1.Size = new System.Drawing.Size(500, 355);
			this.alignmentPage1.TabIndex = 0;
			// 
			// borderPage
			// 
			this.borderPage.Dock = System.Windows.Forms.DockStyle.Fill;
			this.borderPage.Grid = null;
			this.borderPage.Location = new System.Drawing.Point(0, 0);
			this.borderPage.Name = "borderPage";
			this.borderPage.Size = new System.Drawing.Size(500, 355);
			this.borderPage.TabIndex = 0;
			// 
			// fillPage1
			// 
			this.fillPage1.Dock = System.Windows.Forms.DockStyle.Fill;
			this.fillPage1.Grid = null;
			this.fillPage1.Location = new System.Drawing.Point(3, 3);
			this.fillPage1.Name = "fillPage1";
			this.fillPage1.Size = new System.Drawing.Size(494, 349);
			this.fillPage1.TabIndex = 0;
			// 
			// protectionPage1
			// 
			this.protectionPage1.Dock = System.Windows.Forms.DockStyle.Fill;
			this.protectionPage1.Grid = null;
			this.protectionPage1.Location = new System.Drawing.Point(3, 3);
			this.protectionPage1.Name = "protectionPage1";
			this.protectionPage1.Size = new System.Drawing.Size(494, 349);
			this.protectionPage1.TabIndex = 0;
			// 
			// PropertyForm
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.CancelButton = this.btnCancel;
			this.ClientSize = new System.Drawing.Size(527, 427);
			this.Controls.Add(this.btnOK);
			this.Controls.Add(this.tabControl1);
			this.Controls.Add(this.btnCancel);
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedDialog;
			this.MaximizeBox = false;
			this.MinimizeBox = false;
			this.Name = "PropertyForm";
			this.Padding = new System.Windows.Forms.Padding(6, 7, 6, 7);
			this.ShowInTaskbar = false;
			this.Text = "Format Cells";
			this.tabControl1.ResumeLayout(false);
			this.tabFormat.ResumeLayout(false);
			this.tabAlignment.ResumeLayout(false);
			this.tabBorder.ResumeLayout(false);
			this.tabFill.ResumeLayout(false);
			this.tabProtection.ResumeLayout(false);
			this.ResumeLayout(false);

		}

		#endregion

		private System.Windows.Forms.TabControl tabControl1;
		private System.Windows.Forms.TabPage tabBorder;
		private BorderPropertyPage borderPage;
		private System.Windows.Forms.TabPage tabFormat;
		private FormatPage numberPage;
		private System.Windows.Forms.TabPage tabFill;
		private FillPage fillPage1;
		private System.Windows.Forms.TabPage tabAlignment;
		private Editor.PropertyPages.AlignmentPage alignmentPage1;
		private System.Windows.Forms.TabPage tabProtection;
		private Editor.PropertyPages.ProtectionPage protectionPage1;
		private System.Windows.Forms.Button btnOK;
		private System.Windows.Forms.Button btnCancel;
	}
}