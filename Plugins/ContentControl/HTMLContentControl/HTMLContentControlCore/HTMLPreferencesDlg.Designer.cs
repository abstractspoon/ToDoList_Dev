namespace HTMLContentControl
{
    partial class HTMLPreferencesDlg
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
        private new void InitializeComponent()
        {
			System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(HTMLPreferencesDlg));
			this.enableWatermark = new System.Windows.Forms.CheckBox();
			this.btnBrowseWatermark = new System.Windows.Forms.Button();
			this.watermarkImage = new System.Windows.Forms.TextBox();
			this.m_Panel.SuspendLayout();
			this.SuspendLayout();
			// 
			// m_Panel
			// 
			this.m_Panel.Controls.Add(this.enableWatermark);
			this.m_Panel.Controls.Add(this.btnBrowseWatermark);
			this.m_Panel.Controls.Add(this.watermarkImage);
			this.m_Panel.Size = new System.Drawing.Size(498, 200);
			// 
			// enableWatermark
			// 
			this.enableWatermark.AutoSize = true;
			this.enableWatermark.ForeColor = System.Drawing.SystemColors.WindowText;
			this.enableWatermark.Location = new System.Drawing.Point(10, 12);
			this.enableWatermark.Name = "enableWatermark";
			this.enableWatermark.Size = new System.Drawing.Size(283, 17);
			this.enableWatermark.TabIndex = 9;
			this.enableWatermark.Text = "Display watermark image (applies to all html comments)";
			this.enableWatermark.UseVisualStyleBackColor = true;
			// 
			// btnBrowseWatermark
			// 
			this.btnBrowseWatermark.Location = new System.Drawing.Point(458, 34);
			this.btnBrowseWatermark.Name = "btnBrowseWatermark";
			this.btnBrowseWatermark.Size = new System.Drawing.Size(28, 22);
			this.btnBrowseWatermark.TabIndex = 8;
			this.btnBrowseWatermark.Text = "...";
			this.btnBrowseWatermark.UseVisualStyleBackColor = true;
			// 
			// watermarkImage
			// 
			this.watermarkImage.Location = new System.Drawing.Point(30, 35);
			this.watermarkImage.Name = "watermarkImage";
			this.watermarkImage.Size = new System.Drawing.Size(426, 20);
			this.watermarkImage.TabIndex = 7;
			// 
			// HTMLPreferencesDlg
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(520, 255);
			this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
			this.Name = "HTMLPreferencesDlg";
			this.Padding = new System.Windows.Forms.Padding(10);
			this.Text = "HTML Comments Preferences";
			this.m_Panel.ResumeLayout(false);
			this.m_Panel.PerformLayout();
			this.ResumeLayout(false);

        }

		#endregion

		private System.Windows.Forms.CheckBox enableWatermark;
		private System.Windows.Forms.Button btnBrowseWatermark;
		private System.Windows.Forms.TextBox watermarkImage;
	}
}