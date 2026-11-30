using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json.Serialization;
using System.Threading.Tasks;

namespace ShapesApp
{
    internal class Rectangle : Shape
    {
        public override void draw(Graphics g)
        {
            g.DrawRectangle(new Pen(lineColor, lineThickness), x, y, width, height);
            fill(g);
        }

        public void fill(Graphics g)
        {
            g.FillRectangle(brush, x, y, width, height);
        }
    }
}
