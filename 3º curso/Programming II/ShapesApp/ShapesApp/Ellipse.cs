using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json.Serialization;
using System.Threading.Tasks;

namespace ShapesApp
{
    internal class Ellipse : Shape
    {
        public override void draw(Graphics g)
        {
            g.DrawEllipse(new Pen(lineColor, lineThickness), x, y, width, height);
            fill(g);
        }

        public void fill(Graphics g)
        {
            g.FillEllipse(brush, x, y, width, height);
        }
    }
}
