namespace ShapesApp
{
    partial class MainShapes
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
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(MainShapes));
            toolStrip1 = new ToolStrip();
            btnRectangle = new ToolStripButton();
            btnEllipse = new ToolStripButton();
            btnTriangle = new ToolStripButton();
            toolStripSeparator1 = new ToolStripSeparator();
            btnColor = new ToolStripButton();
            toolStripSeparator2 = new ToolStripSeparator();
            btnMove = new ToolStripButton();
            toolStripButton1 = new ToolStripButton();
            toolStripSeparator3 = new ToolStripSeparator();
            btnSave = new ToolStripButton();
            btnLoad = new ToolStripButton();
            nudlineThickness = new NumericUpDown();
            toolStrip1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)nudlineThickness).BeginInit();
            SuspendLayout();
            // 
            // toolStrip1
            // 
            toolStrip1.ImageScalingSize = new Size(24, 24);
            toolStrip1.Items.AddRange(new ToolStripItem[] { btnRectangle, btnEllipse, btnTriangle, toolStripSeparator1, btnColor, toolStripSeparator2, btnMove, toolStripButton1, toolStripSeparator3, btnSave, btnLoad });
            toolStrip1.Location = new Point(0, 0);
            toolStrip1.Name = "toolStrip1";
            toolStrip1.Size = new Size(1064, 51);
            toolStrip1.TabIndex = 0;
            toolStrip1.Text = "toolStrip1";
            // 
            // btnRectangle
            // 
            btnRectangle.Image = (Image)resources.GetObject("btnRectangle.Image");
            btnRectangle.ImageTransparentColor = Color.Magenta;
            btnRectangle.Name = "btnRectangle";
            btnRectangle.Size = new Size(79, 48);
            btnRectangle.Text = "Rectangle";
            btnRectangle.TextImageRelation = TextImageRelation.ImageAboveText;
            btnRectangle.Click += btnRectangle_Click;
            // 
            // btnEllipse
            // 
            btnEllipse.Image = (Image)resources.GetObject("btnEllipse.Image");
            btnEllipse.ImageTransparentColor = Color.Magenta;
            btnEllipse.Name = "btnEllipse";
            btnEllipse.Size = new Size(56, 48);
            btnEllipse.Text = "Ellipse";
            btnEllipse.TextImageRelation = TextImageRelation.ImageAboveText;
            btnEllipse.Click += btnEllipse_Click;
            // 
            // btnTriangle
            // 
            btnTriangle.Image = (Image)resources.GetObject("btnTriangle.Image");
            btnTriangle.ImageTransparentColor = Color.Magenta;
            btnTriangle.Name = "btnTriangle";
            btnTriangle.Size = new Size(66, 48);
            btnTriangle.Text = "Triangle";
            btnTriangle.TextImageRelation = TextImageRelation.ImageAboveText;
            btnTriangle.Click += btnTriangle_Click;
            // 
            // toolStripSeparator1
            // 
            toolStripSeparator1.Name = "toolStripSeparator1";
            toolStripSeparator1.Size = new Size(6, 51);
            // 
            // btnColor
            // 
            btnColor.Image = (Image)resources.GetObject("btnColor.Image");
            btnColor.ImageTransparentColor = Color.Magenta;
            btnColor.Name = "btnColor";
            btnColor.Size = new Size(49, 48);
            btnColor.Text = "Color";
            btnColor.TextImageRelation = TextImageRelation.ImageAboveText;
            btnColor.Click += btnColor_Click;
            // 
            // toolStripSeparator2
            // 
            toolStripSeparator2.Name = "toolStripSeparator2";
            toolStripSeparator2.Size = new Size(6, 51);
            // 
            // btnMove
            // 
            btnMove.Image = (Image)resources.GetObject("btnMove.Image");
            btnMove.ImageTransparentColor = Color.Magenta;
            btnMove.Name = "btnMove";
            btnMove.Size = new Size(50, 48);
            btnMove.Text = "Move";
            btnMove.TextImageRelation = TextImageRelation.ImageAboveText;
            btnMove.Click += btnMove_Click;
            // 
            // toolStripButton1
            // 
            toolStripButton1.Image = (Image)resources.GetObject("toolStripButton1.Image");
            toolStripButton1.ImageTransparentColor = Color.Magenta;
            toolStripButton1.Name = "toolStripButton1";
            toolStripButton1.Size = new Size(69, 48);
            toolStripButton1.Text = "Animate";
            toolStripButton1.TextImageRelation = TextImageRelation.ImageAboveText;
            toolStripButton1.Click += toolStripButton1_Click;
            // 
            // toolStripSeparator3
            // 
            toolStripSeparator3.Name = "toolStripSeparator3";
            toolStripSeparator3.Size = new Size(6, 51);
            // 
            // btnSave
            // 
            btnSave.Image = (Image)resources.GetObject("btnSave.Image");
            btnSave.ImageTransparentColor = Color.Magenta;
            btnSave.Name = "btnSave";
            btnSave.Size = new Size(44, 48);
            btnSave.Text = "Save";
            btnSave.TextImageRelation = TextImageRelation.ImageAboveText;
            btnSave.Click += btnSave_Click;
            // 
            // btnLoad
            // 
            btnLoad.Image = (Image)resources.GetObject("btnLoad.Image");
            btnLoad.ImageTransparentColor = Color.Magenta;
            btnLoad.Name = "btnLoad";
            btnLoad.Size = new Size(46, 48);
            btnLoad.Text = "Load";
            btnLoad.TextImageRelation = TextImageRelation.ImageAboveText;
            btnLoad.Click += btnLoad_Click;
            // 
            // nudlineThickness
            // 
            nudlineThickness.DecimalPlaces = 1;
            nudlineThickness.Increment = new decimal(new int[] { 5, 0, 0, 65536 });
            nudlineThickness.Location = new Point(14, 65);
            nudlineThickness.Margin = new Padding(3, 4, 3, 4);
            nudlineThickness.Name = "nudlineThickness";
            nudlineThickness.Size = new Size(59, 27);
            nudlineThickness.TabIndex = 1;
            nudlineThickness.Value = new decimal(new int[] { 1, 0, 0, 0 });
            nudlineThickness.ValueChanged += nudlineThickness_ValueChanged;
            // 
            // MainShapes
            // 
            AutoScaleDimensions = new SizeF(8F, 20F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(1064, 441);
            Controls.Add(nudlineThickness);
            Controls.Add(toolStrip1);
            Margin = new Padding(2, 3, 2, 3);
            Name = "MainShapes";
            Text = "Shapes Application";
            WindowState = FormWindowState.Maximized;
            Paint += MainShapes_Paint;
            MouseDown += MainShapes_MouseDown;
            MouseMove += MainShapes_MouseMove;
            MouseUp += MainShapes_MouseUp;
            toolStrip1.ResumeLayout(false);
            toolStrip1.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)nudlineThickness).EndInit();
            ResumeLayout(false);
            PerformLayout();
        }

        #endregion

        private ToolStrip toolStrip1;
        private ToolStripButton btnRectangle;
        private ToolStripButton btnEllipse;
        private ToolStripButton btnColor;
        private ToolStripSeparator toolStripSeparator1;
        private NumericUpDown nudlineThickness;
        private ToolStripButton btnTriangle;
        private ToolStripSeparator toolStripSeparator2;
        private ToolStripButton btnSave;
        private ToolStripButton btnLoad;
        private ToolStripButton btnMove;
        private ToolStripSeparator toolStripSeparator3;
        private ToolStripButton toolStripButton1;
    }
}
