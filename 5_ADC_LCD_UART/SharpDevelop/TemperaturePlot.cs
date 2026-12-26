using System.Collections.Generic;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Globalization;
using System.Windows.Forms;

namespace IleriMikroOdev
{
    public sealed class TemperaturePlot : Panel
    {
        private const int MaxSamples = 120;
        private readonly List<double> samples = new List<double>();

        public TemperaturePlot()
        {
            BackColor = Color.White;
            BorderStyle = BorderStyle.FixedSingle;
            DoubleBuffered = true;
        }

        public void AddSample(double temperature)
        {
            samples.Add(temperature);
            if (samples.Count > MaxSamples) samples.RemoveAt(0);
            Invalidate();
        }

        protected override void OnPaint(PaintEventArgs e)
        {
            base.OnPaint(e);
            Graphics g = e.Graphics;
            Rectangle area = ClientRectangle;
            area.Inflate(-48, -36);
            if (area.Width < 10 || area.Height < 10) return;

            using (Pen gridPen = new Pen(Color.LightGray))
            using (Pen curvePen = new Pen(Color.RoyalBlue, 2.0f))
            using (Brush textBrush = new SolidBrush(Color.DimGray))
            using (Font titleFont = new Font(Font.FontFamily, 10, FontStyle.Bold))
            {
                g.SmoothingMode = SmoothingMode.AntiAlias;
                g.DrawString("Sıcaklık grafiği (°C)", titleFont, textBrush, 8, 8);
                for (int i = 0; i <= 4; i++)
                {
                    float y = area.Top + area.Height * i / 4.0f;
                    g.DrawLine(gridPen, area.Left, y, area.Right, y);
                }
                g.DrawRectangle(Pens.Gray, area);

                if (samples.Count == 0)
                {
                    g.DrawString("Seri porttan ölçüm bekleniyor", Font, textBrush,
                                 area.Left + 8, area.Top + 8);
                    return;
                }

                double min = samples[0];
                double max = samples[0];
                foreach (double value in samples)
                {
                    if (value < min) min = value;
                    if (value > max) max = value;
                }
                if (max - min < 1.0) { min -= 0.5; max += 0.5; }

                g.DrawString(max.ToString("0.0", CultureInfo.InvariantCulture), Font,
                             textBrush, 4, area.Top - 7);
                g.DrawString(min.ToString("0.0", CultureInfo.InvariantCulture), Font,
                             textBrush, 4, area.Bottom - 8);

                if (samples.Count > 1)
                {
                    PointF[] points = new PointF[samples.Count];
                    for (int i = 0; i < samples.Count; i++)
                    {
                        float x = area.Left + area.Width * i / (float)(samples.Count - 1);
                        float y = area.Bottom - (float)((samples[i] - min) / (max - min)) * area.Height;
                        points[i] = new PointF(x, y);
                    }
                    g.DrawLines(curvePen, points);
                }
            }
        }
    }
}
