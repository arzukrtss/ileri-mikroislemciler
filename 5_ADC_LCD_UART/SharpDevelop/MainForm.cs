using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.IO.Ports;
using System.Windows.Forms;

namespace IleriMikroOdev
{
	public partial class MainForm : Form
	{
		private readonly List<double> temperatureHistory = new List<double>();

		public MainForm()
		{
			InitializeComponent();
			serialPort1.NewLine = "\n";
			serialPort1.DataReceived += SerialPort1DataReceived;
			panelGrafik.Paint += PanelGrafikPaint;
			FormClosing += MainFormFormClosing;
		}

		private void PanelGrafikPaint(object sender, PaintEventArgs e)
		{
			Rectangle chart = panelGrafik.ClientRectangle;
			chart.Inflate(-38, -30);
			if (chart.Width < 20 || chart.Height < 20) return;

			for (int i = 0; i <= 4; i++) {
				int y = chart.Top + chart.Height * i / 4;
				e.Graphics.DrawLine(Pens.LightGray, chart.Left, y, chart.Right, y);
			}
			e.Graphics.DrawRectangle(Pens.Gray, chart);
			e.Graphics.DrawString("Sicaklik grafigi (C)", Font, Brushes.DimGray, 8, 6);
			if (temperatureHistory.Count == 0) {
				e.Graphics.DrawString("Seri porttan veri bekleniyor", Font, Brushes.DimGray,
				                      chart.Left + 8, chart.Top + 8);
				return;
			}

			double min = temperatureHistory[0];
			double max = temperatureHistory[0];
			foreach (double value in temperatureHistory) {
				if (value < min) min = value;
				if (value > max) max = value;
			}
			if (max - min < 1.0) { min -= 0.5; max += 0.5; }
			if (temperatureHistory.Count > 1) {
				Point[] points = new Point[temperatureHistory.Count];
				for (int i = 0; i < temperatureHistory.Count; i++) {
					int x = chart.Left + chart.Width * i / (temperatureHistory.Count - 1);
					int y = chart.Bottom - (int)((temperatureHistory[i] - min) / (max - min) * chart.Height);
					points[i] = new Point(x, y);
				}
				e.Graphics.DrawLines(Pens.RoyalBlue, points);
			}
		}

		private void ButtonPortAcClick(object sender, EventArgs e)
		{
			if (serialPort1.IsOpen) {
				labelDurum.Text = "Port zaten acik";
				return;
			}

			try {
				serialPort1.PortName = textBoxComNo.Text.Trim();
				serialPort1.BaudRate = Int32.Parse(textBoxBaudRate.Text.Trim(), CultureInfo.InvariantCulture);
				serialPort1.DataBits = 8;
				serialPort1.Parity = Parity.None;
				serialPort1.StopBits = StopBits.One;
				serialPort1.Open();
				labelDurum.Text = "Baglandi: " + serialPort1.PortName;
			} catch (Exception ex) {
				MessageBox.Show(this, ex.Message, "Seri port acilamadi",
				                MessageBoxButtons.OK, MessageBoxIcon.Error);
			}
		}

		private void ButtonPortKapatClick(object sender, EventArgs e)
		{
			if (serialPort1.IsOpen) {
				serialPort1.Close();
			}
			labelDurum.Text = "Port kapali";
		}

		private void ButtonGonderClick(object sender, EventArgs e)
		{
			if (!serialPort1.IsOpen) {
				labelDurum.Text = "Once portu acin";
				return;
			}

			string message = textBoxGidecekVeri.Text.Trim();
			if (message.Length == 0) return;
			if (message[0] != '*' && message[0] != '#') message = "*" + message;
			serialPort1.WriteLine(message);
			labelDurum.Text = "Gonderildi: " + message;
		}

		private void ButtonSaatGonderClick(object sender, EventArgs e)
		{
			if (!serialPort1.IsOpen) {
				labelDurum.Text = "Once portu acin";
				return;
			}

			string clock = DateTime.Now.ToString("HH:mm:ss", CultureInfo.InvariantCulture);
			textBoxSaat.Text = clock;
			serialPort1.WriteLine("#" + clock);
			labelDurum.Text = "Saat gonderildi: " + clock;
		}

		private void SerialPort1DataReceived(object sender, SerialDataReceivedEventArgs e)
		{
			try {
				string line = serialPort1.ReadLine().Trim();
				int adc = -1;
				double temperature = Double.NaN;
				bool adcOk = false;
				bool temperatureOk = false;

				string[] fields = line.Split(';');
				foreach (string field in fields) {
					if (field.StartsWith("ADC=", StringComparison.Ordinal)) {
						adcOk = Int32.TryParse(field.Substring(4), NumberStyles.Integer,
						                       CultureInfo.InvariantCulture, out adc);
					} else if (field.StartsWith("TEMP=", StringComparison.Ordinal)) {
						temperatureOk = Double.TryParse(field.Substring(5), NumberStyles.Float,
						                               CultureInfo.InvariantCulture, out temperature);
					}
				}

				BeginInvoke((MethodInvoker)delegate {
					textBoxGelenVeri.Text = line;
					if (adcOk) textBoxAdc.Text = adc.ToString("D4", CultureInfo.InvariantCulture);
					if (temperatureOk) {
						textBoxSicaklik.Text = temperature.ToString("0.0", CultureInfo.InvariantCulture);
						temperatureHistory.Add(temperature);
						if (temperatureHistory.Count > 120) temperatureHistory.RemoveAt(0);
						panelGrafik.Invalidate();
					}
					labelDurum.Text = "Veri alindi";
				});
			} catch (TimeoutException) {
			} catch (InvalidOperationException) {
			}
		}

		private void MainFormFormClosing(object sender, FormClosingEventArgs e)
		{
			if (serialPort1.IsOpen) serialPort1.Close();
			serialPort1.Dispose();
		}
	}
}
