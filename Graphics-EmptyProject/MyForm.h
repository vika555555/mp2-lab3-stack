#pragma once
#include <string>
#include <vector>
#include <cmath>
#include <msclr/marshal_cppstd.h>
#include "../calculator/calc.h" 

namespace CppWinForm1 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
		}

	protected:
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::TextBox^ textBox1;
	private: System::Windows::Forms::Button^ button1;
	private: System::Windows::Forms::TextBox^ textBox2;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::Label^ label9;
	private: System::Windows::Forms::Label^ label10;
	private: System::Windows::Forms::TextBox^ textBox3;
	private: System::Windows::Forms::TextBox^ textBox4;
	private: System::Windows::Forms::Label^ label11;
	private: System::Windows::Forms::Label^ label12;
	private: System::Windows::Forms::TextBox^ textBox5;
	private: System::Windows::Forms::TextBox^ textBox6;

	private:
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->textBox2 = (gcnew System::Windows::Forms::TextBox());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->label9 = (gcnew System::Windows::Forms::Label());
			this->label10 = (gcnew System::Windows::Forms::Label());
			this->textBox3 = (gcnew System::Windows::Forms::TextBox());
			this->textBox4 = (gcnew System::Windows::Forms::TextBox());
			this->label11 = (gcnew System::Windows::Forms::Label());
			this->label12 = (gcnew System::Windows::Forms::Label());
			this->textBox5 = (gcnew System::Windows::Forms::TextBox());
			this->textBox6 = (gcnew System::Windows::Forms::TextBox());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(48, 34);
			this->label1->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(188, 33);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Выражение: ";
			// 
			// textBox1
			// 
			this->textBox1->Location = System::Drawing::Point(45, 126);
			this->textBox1->Margin = System::Windows::Forms::Padding(4);
			this->textBox1->Name = L"textBox1";
			this->textBox1->Size = System::Drawing::Size(483, 40);
			this->textBox1->TabIndex = 1;
			this->textBox1->Text = L"sin(x) + x^2 / 10";
			this->textBox1->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &MyForm::textBox1_KeyPress);
			// 
			// button1
			// 
			this->button1->Location = System::Drawing::Point(328, 262);
			this->button1->Margin = System::Windows::Forms::Padding(4);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(200, 54);
			this->button1->TabIndex = 2;
			this->button1->Text = L"Вычислить";
			this->button1->UseVisualStyleBackColor = true;
			this->button1->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);
			// 
			// textBox2
			// 
			this->textBox2->Location = System::Drawing::Point(108, 270);
			this->textBox2->Margin = System::Windows::Forms::Padding(4);
			this->textBox2->Name = L"textBox2";
			this->textBox2->Size = System::Drawing::Size(88, 40);
			this->textBox2->TabIndex = 3;
			this->textBox2->Text = L"0";
			this->textBox2->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &MyForm::textBox1_KeyPress);
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(48, 273);
			this->label2->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(38, 33);
			this->label2->TabIndex = 4;
			this->label2->Text = L"х:";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(46, 405);
			this->label3->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(307, 33);
			this->label3->TabIndex = 5;
			this->label3->Text = L"Постфиксная запись:";
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(46, 467);
			this->label4->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(279, 33);
			this->label4->TabIndex = 6;
			this->label4->Text = L"Инфиксная запись:";
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(457, 405);
			this->label5->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(25, 33);
			this->label5->TabIndex = 7;
			this->label5->Text = L"-";
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(457, 467);
			this->label6->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(25, 33);
			this->label6->TabIndex = 8;
			this->label6->Text = L"-";
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Location = System::Drawing::Point(46, 532);
			this->label7->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(296, 33);
			this->label7->TabIndex = 9;
			this->label7->Text = L"Итоговый результат:";
			// 
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Location = System::Drawing::Point(457, 532);
			this->label8->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(25, 33);
			this->label8->TabIndex = 10;
			this->label8->Text = L"-";
			// 
			// pictureBox1
			// 
			this->pictureBox1->BackColor = System::Drawing::SystemColors::ButtonHighlight;
			this->pictureBox1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->pictureBox1->Location = System::Drawing::Point(749, 34);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(598, 327);
			this->pictureBox1->TabIndex = 11;
			this->pictureBox1->TabStop = false;
			// 
			// label9
			// 
			this->label9->AutoSize = true;
			this->label9->Location = System::Drawing::Point(749, 398);
			this->label9->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label9->Name = L"label9";
			this->label9->Size = System::Drawing::Size(82, 33);
			this->label9->TabIndex = 12;
			this->label9->Text = L"Xmin";
			// 
			// label10
			// 
			this->label10->AutoSize = true;
			this->label10->Location = System::Drawing::Point(749, 460);
			this->label10->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label10->Name = L"label10";
			this->label10->Size = System::Drawing::Size(90, 33);
			this->label10->TabIndex = 13;
			this->label10->Text = L"Xmax";
			// 
			// textBox3
			// 
			this->textBox3->Location = System::Drawing::Point(875, 395);
			this->textBox3->Margin = System::Windows::Forms::Padding(4);
			this->textBox3->Name = L"textBox3";
			this->textBox3->Size = System::Drawing::Size(88, 40);
			this->textBox3->TabIndex = 14;
			this->textBox3->Text = L"-10";
			this->textBox3->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &MyForm::textBox1_KeyPress);
			// 
			// textBox4
			// 
			this->textBox4->Location = System::Drawing::Point(875, 460);
			this->textBox4->Margin = System::Windows::Forms::Padding(4);
			this->textBox4->Name = L"textBox4";
			this->textBox4->Size = System::Drawing::Size(88, 40);
			this->textBox4->TabIndex = 15;
			this->textBox4->Text = L"10";
			this->textBox4->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &MyForm::textBox1_KeyPress);
			// 
			// label11
			// 
			this->label11->AutoSize = true;
			this->label11->Location = System::Drawing::Point(1040, 398);
			this->label11->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label11->Name = L"label11";
			this->label11->Size = System::Drawing::Size(82, 33);
			this->label11->TabIndex = 16;
			this->label11->Text = L"Ymin";
			// 
			// label12
			// 
			this->label12->AutoSize = true;
			this->label12->Location = System::Drawing::Point(1040, 460);
			this->label12->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label12->Name = L"label12";
			this->label12->Size = System::Drawing::Size(90, 33);
			this->label12->TabIndex = 17;
			this->label12->Text = L"Ymax";
			// 
			// textBox5
			// 
			this->textBox5->Location = System::Drawing::Point(1166, 395);
			this->textBox5->Margin = System::Windows::Forms::Padding(4);
			this->textBox5->Name = L"textBox5";
			this->textBox5->Size = System::Drawing::Size(88, 40);
			this->textBox5->TabIndex = 18;
			this->textBox5->Text = L"-10";
			this->textBox5->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &MyForm::textBox1_KeyPress);
			// 
			// textBox6
			// 
			this->textBox6->Location = System::Drawing::Point(1166, 460);
			this->textBox6->Margin = System::Windows::Forms::Padding(4);
			this->textBox6->Name = L"textBox6";
			this->textBox6->Size = System::Drawing::Size(88, 40);
			this->textBox6->TabIndex = 19;
			this->textBox6->Text = L"10";
			this->textBox6->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &MyForm::textBox1_KeyPress);
			// 
			// MyForm
			// 
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::None;
			this->ClientSize = System::Drawing::Size(1674, 679);
			this->Controls->Add(this->textBox6);
			this->Controls->Add(this->textBox5);
			this->Controls->Add(this->label12);
			this->Controls->Add(this->label11);
			this->Controls->Add(this->textBox4);
			this->Controls->Add(this->textBox3);
			this->Controls->Add(this->label10);
			this->Controls->Add(this->label9);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->label8);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->textBox2);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->label1);
			this->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.875F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->Margin = System::Windows::Forms::Padding(4);
			this->Name = L"MyForm";
			this->Text = L"Калькулятор и графики функций";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private: double ParseDouble(std::string s, double defVal) {
		if (s.empty()) return defVal;
		for (size_t i = 0; i < s.length(); i++) {
			if (s[i] == ',') s[i] = '.';
		}
		size_t idx = 0;
		double val = std::stod(s, &idx);
		if (idx != s.length()) throw std::runtime_error("Некорректное число в параметрах");
		return val;
	}

	private: float ToScreenX(double x, double xMin, double xMax, int w) {
		return (float)((x - xMin) / (xMax - xMin) * w);
	}

	private: float ToScreenY(double y, double yMin, double yMax, int h) {
		return (float)(h - (y - yMin) / (yMax - yMin) * h);
	}

	private: double GetGridStep(double range) {
		double rough = range / 10.0;
		double power = std::pow(10.0, std::floor(std::log10(rough)));
		double norm = rough / power;
		if (norm < 1.5) return 1.0 * power;
		if (norm < 3.5) return 2.0 * power;
		if (norm < 7.5) return 5.0 * power;
		return 10.0 * power;
	}

	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
		std::string expr = msclr::interop::marshal_as<std::string>(textBox1->Text);
		std::string x_str = msclr::interop::marshal_as<std::string>(textBox2->Text);
		std::string xmin_str = msclr::interop::marshal_as<std::string>(textBox3->Text);
		std::string xmax_str = msclr::interop::marshal_as<std::string>(textBox4->Text);
		std::string ymin_str = msclr::interop::marshal_as<std::string>(textBox5->Text);
		std::string ymax_str = msclr::interop::marshal_as<std::string>(textBox6->Text);

		try {
			double x = ParseDouble(x_str, 0.0);
			double xMin = ParseDouble(xmin_str, -10.0);
			double xMax = ParseDouble(xmax_str, 10.0);
			double yMin = ParseDouble(ymin_str, -10.0);
			double yMax = ParseDouble(ymax_str, 10.0);

			Calculator calc;
			calc.set_expression(expr);
			double result = calc.CalcPost(x);

			label5->Text = gcnew System::String(calc.get_postfix().c_str());
			label6->Text = gcnew System::String(calc.post_to_inf().c_str());

			label7->ForeColor = System::Drawing::Color::Black;
			label7->Text = L"Итоговый результат:";
			label8->Text = result.ToString("G10");

			DrawGraph(calc, xMin, xMax, yMin, yMax, x, result);
		}
		catch (const std::exception& ex) {
			label5->Text = "-";
			label6->Text = "-";
			label8->Text = "";

			label7->ForeColor = System::Drawing::Color::Red;
			label7->Text = L"Ошибка: " + gcnew System::String(ex.what());
			pictureBox1->Image = nullptr;
		}
	}

	private: void DrawGraph(Calculator& calc, double xMin, double xMax, double yMin, double yMax, double targetX, double targetY) {
		if (xMin >= xMax) throw std::runtime_error("Xmin должен быть меньше Xmax");
		if (yMin >= yMax) throw std::runtime_error("Ymin должен быть меньше Ymax");

		int w = pictureBox1->Width;
		int h = pictureBox1->Height;
		Bitmap^ bmp = gcnew Bitmap(w, h);
		Graphics^ g = Graphics::FromImage(bmp);
		g->Clear(Color::White);
		g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

		double xRange = xMax - xMin;
		double yRange = yMax - yMin;

		int steps = w * 4;
		double dx = xRange / steps;
		std::vector<double> xs(steps + 1), ys(steps + 1);
		std::vector<bool> valid(steps + 1, false);

		for (int i = 0; i <= steps; i++) {
			double x = xMin + i * dx;
			xs[i] = x;
			try {
				double y = calc.CalcPost(x);
				if (std::isfinite(y)) {
					ys[i] = y;
					valid[i] = true;
				}
			}
			catch (...) {
				valid[i] = false;
			}
		}

		// Координатная сетка с привязкой к круглым числам по X и Y
		Pen^ gridPen = gcnew Pen(Color::FromArgb(230, 230, 230), 1.0f);
		double stepX = GetGridStep(xRange);
		double stepY = GetGridStep(yRange);

		double startX = std::ceil(xMin / stepX) * stepX;
		for (double gx = startX; gx <= xMax; gx += stepX) {
			float sx = ToScreenX(gx, xMin, xMax, w);
			g->DrawLine(gridPen, sx, 0.0f, sx, (float)h);
		}

		double startY = std::ceil(yMin / stepY) * stepY;
		for (double gy = startY; gy <= yMax; gy += stepY) {
			float sy = ToScreenY(gy, yMin, yMax, h);
			g->DrawLine(gridPen, 0.0f, sy, (float)w, sy);
		}

		// Оси X и Y
		Pen^ axisPen = gcnew Pen(Color::Black, 1.5f);
		if (yMin <= 0 && yMax >= 0) {
			float y0 = ToScreenY(0, yMin, yMax, h);
			g->DrawLine(axisPen, 0.0f, y0, (float)w, y0);
		}
		if (xMin <= 0 && xMax >= 0) {
			float x0 = ToScreenX(0, xMin, xMax, w);
			g->DrawLine(axisPen, x0, 0.0f, x0, (float)h);
		}

		// График функции с аккуратной обрезкой у границ
		Pen^ graphPen = gcnew Pen(Color::RoyalBlue, 2.2f);
		for (int i = 0; i < steps; i++) {
			if (valid[i] && valid[i + 1]) {
				// Пропускаем разрывы асимптот (например, у tg(x) или 1/x)
				if (ys[i] * ys[i + 1] < 0 && std::fabs(ys[i + 1] - ys[i]) > yRange) {
					continue;
				}
				if ((ys[i] >= yMin && ys[i] <= yMax) || (ys[i + 1] >= yMin && ys[i + 1] <= yMax)) {
					double y1 = std::fmax(yMin, std::fmin(yMax, ys[i]));
					double y2 = std::fmax(yMin, std::fmin(yMax, ys[i + 1]));
					g->DrawLine(
						graphPen,
						ToScreenX(xs[i], xMin, xMax, w),
						ToScreenY(y1, yMin, yMax, h),
						ToScreenX(xs[i + 1], xMin, xMax, w),
						ToScreenY(y2, yMin, yMax, h)
					);
				}
			}
		}

		// Красная точка (x, f(x))
		if (std::isfinite(targetY) && targetX >= xMin && targetX <= xMax && targetY >= yMin && targetY <= yMax) {
			float px = ToScreenX(targetX, xMin, xMax, w);
			float py = ToScreenY(targetY, yMin, yMax, h);
			g->FillEllipse(Brushes::Crimson, px - 4.0f, py - 4.0f, 8.0f, 8.0f);
		}

		// Подписи диапазонов и шага сетки
		System::Drawing::Font^ font = gcnew System::Drawing::Font("Segoe UI", 8.5f);
		Brush^ brush = Brushes::DimGray;
		g->DrawString("X: [" + xMin.ToString("G4") + "; " + xMax.ToString("G4") + "] (шаг " + stepX.ToString("G4") + ")   " +
			"Y: [" + yMin.ToString("G4") + "; " + yMax.ToString("G4") + "] (шаг " + stepY.ToString("G4") + ")",
			font, brush, 8.0f, (float)(h - 22));

		pictureBox1->Image = bmp;
	}

	private: System::Void textBox1_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e) {
		if (e->KeyChar == 13) {
			button1_Click(sender, e);
		}
	}
	};
}
