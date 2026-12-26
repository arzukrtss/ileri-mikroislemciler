namespace IleriMikroOdev
{
	partial class MainForm
	{
		private System.ComponentModel.IContainer components = null;
		private System.IO.Ports.SerialPort serialPort1;
		private System.Windows.Forms.Label labelComNo;
		private System.Windows.Forms.Label labelBaudRate;
		private System.Windows.Forms.Label labelGidecekVeri;
		private System.Windows.Forms.Label labelGelenVeri;
		private System.Windows.Forms.Label labelSaat;
		private System.Windows.Forms.Label labelAdc;
		private System.Windows.Forms.Label labelSicaklik;
		private System.Windows.Forms.Label labelDurum;
		private System.Windows.Forms.TextBox textBoxComNo;
		private System.Windows.Forms.TextBox textBoxBaudRate;
		private System.Windows.Forms.TextBox textBoxGidecekVeri;
		private System.Windows.Forms.TextBox textBoxGelenVeri;
		private System.Windows.Forms.TextBox textBoxSaat;
		private System.Windows.Forms.TextBox textBoxAdc;
		private System.Windows.Forms.TextBox textBoxSicaklik;
		private System.Windows.Forms.Button buttonPortAc;
		private System.Windows.Forms.Button buttonPortKapat;
		private System.Windows.Forms.Button buttonGonder;
		private System.Windows.Forms.Button buttonSaatGonder;
		private System.Windows.Forms.Panel panelGrafik;

		protected override void Dispose(bool disposing)
		{
			if (disposing && (components != null)) components.Dispose();
			base.Dispose(disposing);
		}

		private void InitializeComponent()
		{
			this.components = new System.ComponentModel.Container();
			this.serialPort1 = new System.IO.Ports.SerialPort(this.components);
			this.labelComNo = new System.Windows.Forms.Label();
			this.labelBaudRate = new System.Windows.Forms.Label();
			this.labelGidecekVeri = new System.Windows.Forms.Label();
			this.labelGelenVeri = new System.Windows.Forms.Label();
			this.labelSaat = new System.Windows.Forms.Label();
			this.labelAdc = new System.Windows.Forms.Label();
			this.labelSicaklik = new System.Windows.Forms.Label();
			this.labelDurum = new System.Windows.Forms.Label();
			this.textBoxComNo = new System.Windows.Forms.TextBox();
			this.textBoxBaudRate = new System.Windows.Forms.TextBox();
			this.textBoxGidecekVeri = new System.Windows.Forms.TextBox();
			this.textBoxGelenVeri = new System.Windows.Forms.TextBox();
			this.textBoxSaat = new System.Windows.Forms.TextBox();
			this.textBoxAdc = new System.Windows.Forms.TextBox();
			this.textBoxSicaklik = new System.Windows.Forms.TextBox();
			this.buttonPortAc = new System.Windows.Forms.Button();
			this.buttonPortKapat = new System.Windows.Forms.Button();
			this.buttonGonder = new System.Windows.Forms.Button();
			this.buttonSaatGonder = new System.Windows.Forms.Button();
			this.panelGrafik = new System.Windows.Forms.Panel();
			this.SuspendLayout();
			// Labels
			this.labelComNo.AutoSize = true;
			this.labelComNo.Location = new System.Drawing.Point(34, 34);
			this.labelComNo.Text = "COM no";
			this.labelBaudRate.AutoSize = true;
			this.labelBaudRate.Location = new System.Drawing.Point(34, 83);
			this.labelBaudRate.Text = "Baud rate";
			this.labelGidecekVeri.AutoSize = true;
			this.labelGidecekVeri.Location = new System.Drawing.Point(34, 137);
			this.labelGidecekVeri.Text = "Gidecek veri";
			this.labelSaat.AutoSize = true;
			this.labelSaat.Location = new System.Drawing.Point(34, 188);
			this.labelSaat.Text = "Saat";
			this.labelGelenVeri.AutoSize = true;
			this.labelGelenVeri.Location = new System.Drawing.Point(34, 243);
			this.labelGelenVeri.Text = "Gelen veri";
			this.labelAdc.AutoSize = true;
			this.labelAdc.Location = new System.Drawing.Point(34, 292);
			this.labelAdc.Text = "ADC degeri (4 hane)";
			this.labelSicaklik.AutoSize = true;
			this.labelSicaklik.Location = new System.Drawing.Point(34, 341);
			this.labelSicaklik.Text = "Sicaklik (C)";
			this.labelDurum.AutoSize = true;
			this.labelDurum.Location = new System.Drawing.Point(34, 628);
			this.labelDurum.Text = "Port kapali - COM3 / 9600 baud";
			// Text boxes
			this.textBoxComNo.Location = new System.Drawing.Point(206, 29);
			this.textBoxComNo.Size = new System.Drawing.Size(250, 23);
			this.textBoxComNo.Text = "COM3";
			this.textBoxBaudRate.Location = new System.Drawing.Point(206, 78);
			this.textBoxBaudRate.Size = new System.Drawing.Size(250, 23);
			this.textBoxBaudRate.Text = "9600";
			this.textBoxGidecekVeri.Location = new System.Drawing.Point(206, 132);
			this.textBoxGidecekVeri.Size = new System.Drawing.Size(250, 23);
			this.textBoxGidecekVeri.Text = "Ahmet";
			this.textBoxSaat.Location = new System.Drawing.Point(206, 183);
			this.textBoxSaat.Size = new System.Drawing.Size(250, 23);
			this.textBoxSaat.Text = "12:00:00";
			this.textBoxGelenVeri.Location = new System.Drawing.Point(206, 238);
			this.textBoxGelenVeri.ReadOnly = true;
			this.textBoxGelenVeri.Size = new System.Drawing.Size(740, 23);
			this.textBoxAdc.Location = new System.Drawing.Point(206, 287);
			this.textBoxAdc.ReadOnly = true;
			this.textBoxAdc.Size = new System.Drawing.Size(250, 30);
			this.textBoxAdc.Font = new System.Drawing.Font("Segoe UI", 14F, System.Drawing.FontStyle.Bold);
			this.textBoxSicaklik.Location = new System.Drawing.Point(206, 336);
			this.textBoxSicaklik.ReadOnly = true;
			this.textBoxSicaklik.Size = new System.Drawing.Size(250, 30);
			this.textBoxSicaklik.Font = new System.Drawing.Font("Segoe UI", 14F, System.Drawing.FontStyle.Bold);
			// Buttons
			this.buttonPortAc.Location = new System.Drawing.Point(535, 25);
			this.buttonPortAc.Size = new System.Drawing.Size(190, 38);
			this.buttonPortAc.Text = "Port ac";
			this.buttonPortAc.Click += new System.EventHandler(this.ButtonPortAcClick);
			this.buttonPortKapat.Location = new System.Drawing.Point(756, 25);
			this.buttonPortKapat.Size = new System.Drawing.Size(190, 38);
			this.buttonPortKapat.Text = "PORT KAPAT";
			this.buttonPortKapat.Click += new System.EventHandler(this.ButtonPortKapatClick);
			this.buttonGonder.Location = new System.Drawing.Point(535, 126);
			this.buttonGonder.Size = new System.Drawing.Size(190, 38);
			this.buttonGonder.Text = "Gonder";
			this.buttonGonder.Click += new System.EventHandler(this.ButtonGonderClick);
			this.buttonSaatGonder.Location = new System.Drawing.Point(756, 177);
			this.buttonSaatGonder.Size = new System.Drawing.Size(190, 38);
			this.buttonSaatGonder.Text = "Saat Gonder";
			this.buttonSaatGonder.Click += new System.EventHandler(this.ButtonSaatGonderClick);
			// Temperature plot
			this.panelGrafik.Location = new System.Drawing.Point(500, 282);
			this.panelGrafik.Size = new System.Drawing.Size(446, 318);
			this.panelGrafik.BackColor = System.Drawing.Color.White;
			this.panelGrafik.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			// MainForm
			this.AutoScaleDimensions = new System.Drawing.SizeF(7F, 15F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(990, 670);
			this.Controls.Add(this.labelComNo);
			this.Controls.Add(this.labelBaudRate);
			this.Controls.Add(this.labelGidecekVeri);
			this.Controls.Add(this.labelSaat);
			this.Controls.Add(this.labelGelenVeri);
			this.Controls.Add(this.labelAdc);
			this.Controls.Add(this.labelSicaklik);
			this.Controls.Add(this.labelDurum);
			this.Controls.Add(this.textBoxComNo);
			this.Controls.Add(this.textBoxBaudRate);
			this.Controls.Add(this.textBoxGidecekVeri);
			this.Controls.Add(this.textBoxSaat);
			this.Controls.Add(this.textBoxGelenVeri);
			this.Controls.Add(this.textBoxAdc);
			this.Controls.Add(this.textBoxSicaklik);
			this.Controls.Add(this.buttonPortAc);
			this.Controls.Add(this.buttonPortKapat);
			this.Controls.Add(this.buttonGonder);
			this.Controls.Add(this.buttonSaatGonder);
			this.Controls.Add(this.panelGrafik);
			this.Name = "MainForm";
			this.StartPosition = System.Windows.Forms.FormStartPosition.CenterScreen;
			this.Text = "Odev 5 - LM35 ADC ve sicaklik";
			this.ResumeLayout(false);
			this.PerformLayout();
		}
	}
}
