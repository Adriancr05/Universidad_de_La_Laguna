using System.Timers;

namespace ShapesApp
{
    public partial class MainShapes : Form
    {
        Shape shape;
        ShapeList shapes = new();
        Point mouseDown;
        Color lineColor = Color.Black;
        float lineThickness = 1.0f;

        public MainShapes()
        {
            InitializeComponent();
        }

        private Shape setShape(Shape shape)
        {
            shape.lineColor = lineColor;
            shape.lineThickness = lineThickness;
            shape.brush = new SolidBrush(lineColor);
            return shape;
        }

        private void btnRectangle_Click(object sender, EventArgs e)
        {
            shape = setShape(new Rectangle());
        }

        private void btnEllipse_Click(object sender, EventArgs e)
        {
            shape = setShape(new Ellipse());
        }

        private void btnTriangle_Click(object sender, EventArgs e)
        {
            shape = setShape(new Triangle());
        }

        private void MainShapes_MouseDown(object sender, MouseEventArgs e)
        {
            mouseDown = e.Location;
        }

        private void MainShapes_MouseMove(object sender, MouseEventArgs e)
        {
            if (e.Button == MouseButtons.Left && shape != null)
            {
                shape.x = Math.Min(mouseDown.X, e.X);
                shape.y = Math.Min(mouseDown.Y, e.Y);
                shape.width = Math.Abs(mouseDown.X - e.X);
                shape.height = Math.Abs(mouseDown.Y - e.Y);
                Invalidate();
            }
        }

        private void MainShapes_MouseUp(object sender, MouseEventArgs e)
        {
            if (shape != null) shapes.add(shape);
            shape = null;
        }

        private void MainShapes_Paint(object sender, PaintEventArgs e)
        {
            shape?.draw(e.Graphics);
            shapes.draw(e.Graphics);
        }

        private void btnColor_Click(object sender, EventArgs e)
        {
            ColorDialog colorDialog = new ColorDialog();
            colorDialog.AllowFullOpen = false;
            colorDialog.ShowHelp = true;
            if (colorDialog.ShowDialog() == DialogResult.OK)
            {
                lineColor = colorDialog.Color;
            }
        }

        private void nudlineThickness_ValueChanged(object sender, EventArgs e)
        {
            lineThickness = (float)nudlineThickness.Value;
        }

        private void btnMove_Click(object sender, EventArgs e)
        {
            shapes.moveAroundArea(Width, Height);
            Invalidate();
        }

        private void toolStripButton1_Click(object sender, EventArgs e)
        {
            var timer = new System.Timers.Timer();
            timer.Elapsed += Timer_Elapsed;
            timer.Interval = 200;
            timer.Start();
        }

        private void Timer_Elapsed(object? sender, ElapsedEventArgs e)
        {
            shapes.moveAroundArea(Width, Height);
            Invalidate();
        }

        private void btnSave_Click(object sender, EventArgs e)
        {
            OpenFileDialog dlgFileSave = new OpenFileDialog();

            dlgFileSave.Filter = "JSON (*.json)|*.json";
            dlgFileSave.FilterIndex = 0;
            dlgFileSave.RestoreDirectory = true;

            if (dlgFileSave.ShowDialog() == DialogResult.OK)
            {
                String fn = dlgFileSave.FileName;
                shapes.save(fn);
            }
        }

        private void btnLoad_Click(object sender, EventArgs e)
        {
            OpenFileDialog dlgFileOpen = new OpenFileDialog();

            dlgFileOpen.Filter = "JSON (*.json)|*.json";
            dlgFileOpen.FilterIndex = 0;
            dlgFileOpen.RestoreDirectory = true;

            if (dlgFileOpen.ShowDialog() == DialogResult.OK)
            {
                String fn = dlgFileOpen.FileName;
                shapes.load(fn);
                Invalidate();
            }
        }
    }
}
