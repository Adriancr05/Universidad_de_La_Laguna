using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json.Serialization;
using System.Threading.Tasks;

namespace ShapesApp
{
    internal class Triangle : Shape
    {
        public override void draw(Graphics g)
        {
            Point a = new Point(x, y + height);
            Point b = new Point(x + width, y + height);
            Point c = new Point(x + width / 2, y);
            g.DrawPolygon(new Pen(lineColor, lineThickness), a, b, c);
            fill(g, a, b, c);
        }

        public void fill(Graphics g, Point a, Point b, Point c)
        {
            g.FillPolygon(brush, a, b, c);
        }
    }
}