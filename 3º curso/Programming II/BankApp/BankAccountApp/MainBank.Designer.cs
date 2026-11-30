namespace BankAccountApp
{
    partial class MainBank
    {
        /// <summary>
        ///  Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        ///  Clean up any resources being used.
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
        ///  Required method for Designer support - do not modify
        ///  the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(MainBank));
            lsbAccounts = new ListBox();
            lblAccountName = new Label();
            toolStrip1 = new ToolStrip();
            btnAddAccount = new ToolStripButton();
            btnRemoveAccount = new ToolStripButton();
            toolStripSeparator1 = new ToolStripSeparator();
            btnDeposit = new ToolStripButton();
            btnWithdraw = new ToolStripButton();
            btnTransfer = new ToolStripButton();
            toolStripSeparator2 = new ToolStripSeparator();
            btnPrintRecord = new ToolStripButton();
            nudAmount = new NumericUpDown();
            toolStrip1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)nudAmount).BeginInit();
            SuspendLayout();
            // 
            // lsbAccounts
            // 
            lsbAccounts.FormattingEnabled = true;
            lsbAccounts.Location = new Point(92, 86);
            lsbAccounts.Margin = new Padding(2);
            lsbAccounts.Name = "lsbAccounts";
            lsbAccounts.Size = new Size(313, 164);
            lsbAccounts.TabIndex = 0;
            lsbAccounts.SelectedIndexChanged += lsbAccounts_SelectedIndexChanged;
            // 
            // lblAccountName
            // 
            lblAccountName.AutoSize = true;
            lblAccountName.Location = new Point(477, 64);
            lblAccountName.Margin = new Padding(2, 0, 2, 0);
            lblAccountName.Name = "lblAccountName";
            lblAccountName.Size = new Size(50, 20);
            lblAccountName.TabIndex = 1;
            lblAccountName.Text = "label1";
            // 
            // toolStrip1
            // 
            toolStrip1.ImageScalingSize = new Size(24, 24);
            toolStrip1.Items.AddRange(new ToolStripItem[] { btnAddAccount, btnRemoveAccount, toolStripSeparator1, btnDeposit, btnWithdraw, btnTransfer, toolStripSeparator2, btnPrintRecord });
            toolStrip1.Location = new Point(0, 0);
            toolStrip1.Name = "toolStrip1";
            toolStrip1.Size = new Size(903, 51);
            toolStrip1.TabIndex = 2;
            toolStrip1.Text = "toolStrip1";
            // 
            // btnAddAccount
            // 
            btnAddAccount.Image = (Image)resources.GetObject("btnAddAccount.Image");
            btnAddAccount.ImageTransparentColor = Color.Magenta;
            btnAddAccount.Name = "btnAddAccount";
            btnAddAccount.Size = new Size(123, 48);
            btnAddAccount.Text = "Add Account";
            btnAddAccount.Click += btnAddAccount_Click;
            // 
            // btnRemoveAccount
            // 
            btnRemoveAccount.Image = (Image)resources.GetObject("btnRemoveAccount.Image");
            btnRemoveAccount.ImageTransparentColor = Color.Magenta;
            btnRemoveAccount.Name = "btnRemoveAccount";
            btnRemoveAccount.Size = new Size(149, 48);
            btnRemoveAccount.Text = "Remove Account";
            btnRemoveAccount.Click += btnRemoveAccount_Click;
            // 
            // toolStripSeparator1
            // 
            toolStripSeparator1.Name = "toolStripSeparator1";
            toolStripSeparator1.Size = new Size(6, 51);
            // 
            // btnDeposit
            // 
            btnDeposit.Image = (Image)resources.GetObject("btnDeposit.Image");
            btnDeposit.ImageTransparentColor = Color.Magenta;
            btnDeposit.Name = "btnDeposit";
            btnDeposit.Size = new Size(65, 48);
            btnDeposit.Text = "Deposit";
            btnDeposit.TextImageRelation = TextImageRelation.ImageAboveText;
            btnDeposit.Click += btnDeposit_Click;
            // 
            // btnWithdraw
            // 
            btnWithdraw.Image = (Image)resources.GetObject("btnWithdraw.Image");
            btnWithdraw.ImageTransparentColor = Color.Magenta;
            btnWithdraw.Name = "btnWithdraw";
            btnWithdraw.Size = new Size(77, 48);
            btnWithdraw.Text = "Withdraw";
            btnWithdraw.TextImageRelation = TextImageRelation.ImageAboveText;
            btnWithdraw.Click += btnWithdraw_Click;
            // 
            // btnTransfer
            // 
            btnTransfer.Image = (Image)resources.GetObject("btnTransfer.Image");
            btnTransfer.ImageTransparentColor = Color.Magenta;
            btnTransfer.Name = "btnTransfer";
            btnTransfer.Size = new Size(65, 48);
            btnTransfer.Text = "Transfer";
            btnTransfer.TextImageRelation = TextImageRelation.ImageAboveText;
            btnTransfer.Click += btnTransfer_Click;
            // 
            // toolStripSeparator2
            // 
            toolStripSeparator2.Name = "toolStripSeparator2";
            toolStripSeparator2.Size = new Size(6, 51);
            // 
            // btnPrintRecord
            // 
            btnPrintRecord.Image = (Image)resources.GetObject("btnPrintRecord.Image");
            btnPrintRecord.ImageTransparentColor = Color.Magenta;
            btnPrintRecord.Name = "btnPrintRecord";
            btnPrintRecord.Size = new Size(118, 48);
            btnPrintRecord.Text = "Print Record";
            btnPrintRecord.Click += btnPrintRecord_Click;
            // 
            // nudAmount
            // 
            nudAmount.Location = new Point(477, 96);
            nudAmount.Margin = new Padding(2);
            nudAmount.Maximum = new decimal(new int[] { 10000, 0, 0, 0 });
            nudAmount.Name = "nudAmount";
            nudAmount.Size = new Size(144, 27);
            nudAmount.TabIndex = 3;
            // 
            // MainBank
            // 
            AutoScaleDimensions = new SizeF(8F, 20F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(903, 498);
            Controls.Add(nudAmount);
            Controls.Add(toolStrip1);
            Controls.Add(lblAccountName);
            Controls.Add(lsbAccounts);
            Margin = new Padding(2);
            Name = "MainBank";
            Text = "Bank Application";
            toolStrip1.ResumeLayout(false);
            toolStrip1.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)nudAmount).EndInit();
            ResumeLayout(false);
            PerformLayout();
        }

        #endregion

        private ListBox lsbAccounts;
        private Label lblAccountName;
        private ToolStrip toolStrip1;
        private ToolStripButton btnDeposit;
        private NumericUpDown nudAmount;
        private ToolStripButton btnWithdraw;
        private ToolStripButton btnAddAccount;
        private ToolStripButton btnRemoveAccount;
        private ToolStripSeparator toolStripSeparator1;
        private ToolStripButton btnTransfer;
        private ToolStripSeparator toolStripSeparator2;
        private ToolStripButton btnPrintRecord;
    }
}
