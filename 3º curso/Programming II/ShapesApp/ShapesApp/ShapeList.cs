using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json;
using System.Threading.Tasks;

namespace ShapesApp
{
    internal class ShapeList
    {
        private List<Shape> shapes = [];

        public void add(Shape shape)
        {
            shapes.Add(shape);
        }

        public void draw(Graphics g)
        {
            foreach (Shape shape in shapes)
            {
                shape.draw(g);
            }
        }

        public void moveAroundArea(int areaWidth, int areaHeight)
        {
            foreach (Shape s in shapes)
            {
                if (s.x < 0 || s.x + s.width > areaWidth) s.changeDirectionX();
                if (s.y < 0 || s.y + s.height > areaHeight) s.changeDirectionY();

            }
            move();
        }

        public void move()
        {
            // for each in lambda style
            int step = 20;
            shapes.ForEach(x => x.move(step, step));
        }

        public void save(String filename)
        {
            String shapesSerialized = JsonSerializer.Serialize(shapes);
            File.WriteAllText(filename, shapesSerialized);
        }

        public void load(String filename)
        {
            String fileContent = File.ReadAllText(filename);
            shapes = JsonSerializer.Deserialize<List<Shape>>(fileContent);
        }
    }
}
