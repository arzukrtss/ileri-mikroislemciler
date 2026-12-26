using System;
using System.Drawing;
using System.Globalization;
using System.IO.Ports;
using System.Windows.Forms;

namespace IleriMikroOdev4
{
    public sealed class MainForm : Form
    {
        private readonly SerialPort port = new SerialPort();
        private readonly TextBox portName = new TextBox();
        private readonly TextBox baud = new TextBox();
        private readonly TextBox message = new TextBox();
        private readonly Label status = new Label();
        private readonly Button connect = new Button();

        public MainForm()
        {
            Text = "Odev 4 - UART Saat ve Metin";
            Size = new Size(600, 300);
            StartPosition = FormStartPosition.CenterScreen;
            TableLayoutPanel grid = new TableLayoutPanel();
            grid.Dock = DockStyle.Fill;
            grid.Padding = new Padding(12);
            grid.ColumnCount = 3;
            grid.RowCount = 5;
            grid.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 130));
            grid.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100));
            grid.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 150));
            Controls.Add(grid);

            portName.Text = "COM3";
            baud.Text = "9600";
            message.Text = "Ahmet";
            connect.Text = "Portu Ac";
            connect.Dock = DockStyle.Fill;
            connect.Click += ConnectClick;

            AddLabel(grid, "COM port", 0);
            grid.Controls.Add(portName, 1, 0);
            AddLabel(grid, "Baud", 1);
            grid.Controls.Add(baud, 1, 1);
            grid.Controls.Add(connect, 2, 0);

            AddLabel(grid, "LCD'ye gidecek metin", 2);
            grid.Controls.Add(message, 1, 2);
            Button sendMessage = new Button();
            sendMessage.Text = "Metin Gonder";
            sendMessage.Dock = DockStyle.Fill;
            sendMessage.Click += SendMessageClick;
            grid.Controls.Add(sendMessage, 2, 2);

            AddLabel(grid, "Bilgisayar saati", 3);
            Button sendTime = new Button();
            sendTime.Text = "Saati Gonder";
            sendTime.Dock = DockStyle.Fill;
            sendTime.Click += SendTimeClick;
            grid.Controls.Add(sendTime, 2, 3);

            status.Text = "Saat: #HH:mm:ss | Metin: *isim";
            status.Dock = DockStyle.Fill;
            status.TextAlign = ContentAlignment.MiddleLeft;
            grid.Controls.Add(status, 0, 4);
            grid.SetColumnSpan(status, 3);
            FormClosing += delegate { if (port.IsOpen) port.Close(); port.Dispose(); };
        }

        private static void AddLabel(TableLayoutPanel grid, string text, int row)
        {
            grid.Controls.Add(new Label { Text = text, Dock = DockStyle.Fill,
                TextAlign = ContentAlignment.MiddleLeft }, 0, row);
        }

        private void ConnectClick(object sender, EventArgs e)
        {
            try
            {
                if (port.IsOpen) {
                    port.Close(); connect.Text = "Portu Ac"; status.Text = "Baglanti kapali"; return;
                }
                port.PortName = portName.Text.Trim();
                port.BaudRate = Int32.Parse(baud.Text, CultureInfo.InvariantCulture);
                port.DataBits = 8; port.Parity = Parity.None; port.StopBits = StopBits.One;
                port.NewLine = "\n"; port.Open();
                connect.Text = "Portu Kapat"; status.Text = "Baglandi: " + port.PortName;
            }
            catch (Exception ex) { MessageBox.Show(this, ex.Message, "Seri port", MessageBoxButtons.OK, MessageBoxIcon.Error); }
        }

        private void SendMessageClick(object sender, EventArgs e)
        {
            if (!port.IsOpen) { status.Text = "Once portu acin"; return; }
            string text = message.Text.Trim();
            if (text.Length > 16) text = text.Substring(0, 16);
            port.WriteLine("*" + text);
            status.Text = "Gonderildi: " + text;
        }

        private void SendTimeClick(object sender, EventArgs e)
        {
            if (!port.IsOpen) { status.Text = "Once portu acin"; return; }
            string time = DateTime.Now.ToString("HH:mm:ss", CultureInfo.InvariantCulture);
            port.WriteLine("#" + time);
            status.Text = "Saat gonderildi: " + time;
        }
    }
}
