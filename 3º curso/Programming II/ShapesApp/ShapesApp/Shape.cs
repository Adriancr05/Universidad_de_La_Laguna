using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json;
using System.Text.Json.Serialization;
using System.Threading.Tasks;

namespace ShapesApp
{
    [JsonDerivedType(typeof(Rectangle), typeDiscriminator: "rect")]
    [JsonDerivedType(typeof(Ellipse), typeDiscriminator: "ellipse")]
    [JsonDerivedType(typeof(Triangle), typeDiscriminator: "triangle")]
    internal abstract class Shape
    {
        public int x { get; set; }
        public int y { get; set; }
        public int width { get; set; }
        public int height { get; set; }
        [JsonConverter(typeof(ColorJsonConverter))]
        public Color lineColor { get; set; } = Color.Black;
        [JsonConverter(typeof(SolidBrushJsonConverter))]
        public SolidBrush brush { get; set; } = new SolidBrush(Color.Black);
        public float lineThickness { get; set; } = 1.0f;
        public int directionX = 1;
        public int directionY = 1;

        public abstract void draw(Graphics g);

        public void move(int deltaX, int deltaY)
        {
            x += deltaX * directionX;
            y += deltaY * directionY;
        }

        public void changeDirectionX()
        {
            directionX *= -1;
        }
        public void changeDirectionY()
        {
            directionY *= -1;
        }
    }

    public class ColorJsonConverter : JsonConverter<Color>
    {
        public override Color Read(ref Utf8JsonReader reader, Type typeToConvert, JsonSerializerOptions options)
        {
            var colorString = reader.GetString();
            if (string.IsNullOrEmpty(colorString))
                return Color.Empty;

            try
            {
                return ColorTranslator.FromHtml(colorString);
            }
            catch
            {
                return Color.Empty;
            }
        }

        public override void Write(Utf8JsonWriter writer, Color value, JsonSerializerOptions options)
        {
            string htmlColor = ColorTranslator.ToHtml(value);
            writer.WriteStringValue(htmlColor);
        }
    }

    public class SolidBrushJsonConverter : JsonConverter<SolidBrush>
    {
        public override SolidBrush Read(ref Utf8JsonReader reader, Type typeToConvert, JsonSerializerOptions options)
        {
            var colorString = reader.GetString();
            if (string.IsNullOrEmpty(colorString))
                return new SolidBrush(Color.Black);

            try
            {
                var color = ColorTranslator.FromHtml(colorString);
                return new SolidBrush(color);
            }
            catch
            {
                return new SolidBrush(Color.Black);
            }
        }

        public override void Write(Utf8JsonWriter writer, SolidBrush value, JsonSerializerOptions options)
        {
            string htmlColor = ColorTranslator.ToHtml(value.Color);
            writer.WriteStringValue(htmlColor);
        }
    }
}