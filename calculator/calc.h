#pragma once

#include "../container/cont.h"
#include "../container/token.h"
#include "../stack.h"

#include <string>
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <sstream>

using namespace std;

class Calculator {
	string infix, postfix;
	Container<Token> inf, post;
	TStack<Token> oper;
	TStack<double> num;

	void infix_to_cont() {
		inf.Clr();
		string work_str = "(" + infix + ")";
		int i = 0;

		while (i < work_str.size()) {
			if (work_str[i] == ' ') {
				i++;
				continue;
			}

			if (work_str[i] == '(') {
				inf.pushback(Token(OpenBr, "("));
				i++;
				continue;
			}
			if (work_str[i] == ')') {
				inf.pushback(Token(CloseBr, ")"));
				i++;
				continue;
			}

			if ((work_str[i] >= '0' && work_str[i] <= '9') || work_str[i] == '.') {
				char* p = nullptr;
				const char* start = &work_str[i];
				double val = strtod(start, &p);

				int delta = p - start;
				if (delta == 0) throw runtime_error("Ошибка чтения числа");

				string Str = work_str.substr(i, delta);
				inf.pushback(Token(Number, Str, val));
				i += delta;
				continue;
			}

			if (work_str[i] == '+' || work_str[i] == '-' || work_str[i] == '*' || work_str[i] == '/' || work_str[i] == '^') {
				string op(1, work_str[i]);
				if (op == "-") {
					if (inf.IsEmpty() || inf.back().type == OpenBr || inf.back().type == BinOper || inf.back().type == UnOper) {
						inf.pushback(Token(UnOper, "-"));
					}
					else inf.pushback(Token(BinOper, "-"));
				}
				else inf.pushback(Token(BinOper, op));

				i++;
				continue;
			}

			if ((work_str[i]>='a' && work_str[i]<='z') || (work_str[i]>='A' && work_str[i]<='Z')) {
				string word;
				while (i < work_str.size() && ((work_str[i] >= 'a' && work_str[i] <= 'z') || (work_str[i] >= 'A' && work_str[i] <= 'Z'))) {
					word += tolower(work_str[i]);
					i++; 
				}

				if (word == "x") inf.pushback(Token(Var, "x"));
				else if (word == "e") inf.pushback(Token(Number, "e", 2.71828182845904523536));
				else if (word == "pi") inf.pushback(Token(Number, "pi", 3.14159265358979323846));
				else if (word == "sin" || word == "cos" || word == "tg" || word == "ctg" || word == "ln" || word == "sqrt" || word == "exp")
					inf.pushback(Token(Func, word));
				else throw runtime_error("Неизвестная функция или переменная: " + word);
				continue;
			}
			throw runtime_error("Недопустимый символ в выражении");
		}
	}

	void check() {
		if (inf.get_count() <= 2) throw runtime_error("Выражение пустое");
		
		int count = inf.get_count();
		TStack<char> br(count+ 1);
		
		for (int i = 0; i < count; i++) {
			Token curr = inf[i];
			
			if (curr.type == OpenBr) br.push('(');
			if (curr.type == CloseBr) {
				if (br.IsEmpty()) throw runtime_error("Лишняя закрывающаяся скобка");
				br.pop();
			}

			if (i > 0) {
				Token pred = inf[i - 1];

				if (pred.type == Number || pred.type == Var || pred.type == CloseBr) {
					if (curr.type == Number || curr.type == Var || curr.type == OpenBr || curr.type == Func)
						throw runtime_error("Пропущен знак операции перед '" + curr.str + "'");
				}

				if (pred.type == BinOper || pred.type == UnOper || pred.type == OpenBr) {
					if (curr.type == BinOper || curr.type == CloseBr)
						throw runtime_error("Некорректное расположение '" + curr.str + "'");
				}
				if (pred.type == Func && curr.type != OpenBr)
					throw runtime_error("После функции '" + pred.str + "' ожидается '('");			

			}
		}
		if (!br.IsEmpty()) throw runtime_error("Нехватка закрывающихся скобок");
	}

public:
	Calculator() : oper(100), num(100) {
		infix = "";
		postfix = "";
		inf.Clr();
		post.Clr();
	}

	void to_postfix() {
		post.Clr();
		oper.Clr();
		int count = inf.get_count();

		for (int i = 0; i < count; i++) {
			Token curr = inf[i];

			if (curr.type == Func || curr.type == OpenBr || curr.type == UnOper) {
				oper.push(curr);
				continue;
			}

			if (curr.type == Number || curr.type == Var) {
				post.pushback(curr);
				continue;
			}

			if (curr.type == CloseBr) {
				while (oper.top().type != OpenBr) {
					post.pushback(oper.pop());
				}oper.pop();

				if (!oper.IsEmpty() && oper.top().type == Func)
					post.pushback(oper.pop());

				continue;
			}
			
			if (curr.type == BinOper) {
				while (!oper.IsEmpty()) {
					bool flag = (curr.str == "^")
						? (curr.prior < oper.top().prior)
						: (curr.prior <= oper.top().prior);
					if (flag) post.pushback(oper.pop());
					else break;
				}
				
				oper.push(curr);
				continue;
			}
		}
		ostringstream str;
		str << post;
		postfix = str.str();
	}

	void set_expression(const string& _infix) {
		infix = _infix;
		infix_to_cont();
		check();
		to_postfix();
	}

	double CalcPost(double x = 0.0) {
		if (post.IsEmpty()) throw runtime_error("Выражение не задано");

		num.Clr();
		int count = post.get_count();

		for (int i = 0; i < count; i++) {
			Token curr = post[i];

			if (curr.type == Number) {
				num.push(curr.val);
				continue;
			}

			if (curr.type == Var) {
				num.push(x);
				continue;
			}

			if (curr.type == UnOper) {
				double op = num.pop();
				num.push(-op);
				continue;
			}

			if (curr.type == Func) {
				double op = num.pop();
				if (curr.str == "sin") num.push(sin(op));
				else if (curr.str == "cos") num.push(cos(op));
				else if (curr.str == "tg") {
					if (fabs(cos(op)) < 1e-15) throw runtime_error("Тангенс не определен (деление на 0)");
					num.push(tan(op));
				}
				else if (curr.str == "ctg") {
					if (fabs(sin(op)) < 1e-15) throw runtime_error("Котангенс не определен (деление на 0)");
					num.push(1.0 / tan(op));
				}
				else if (curr.str == "ln") {
					if (op <= 0.0) throw runtime_error("Логарифм от неположительного числа");
					num.push(log(op));
				}
				else if (curr.str == "sqrt") {
					if (op < 0.0) throw runtime_error("Корень из отрицательного числа");
					num.push(sqrt(op));
				}
				else if (curr.str == "exp") {
					num.push(exp(op));
				}
				continue;
			}

			if (curr.type == BinOper) {
				double r = num.pop();
				double l = num.pop();
				double res = 0.0;

				if (curr.str == "+") res = l + r;
				if (curr.str == "-") res = l - r;
				if (curr.str == "*") res = l * r;
				if (curr.str == "/") {
					if (fabs(r) < 1e-15) throw runtime_error("Деление на ноль");
					res = l / r;
				}
				if (curr.str == "^") {
					res = pow(l, r);
					if (isnan(res) || isinf(res)) throw runtime_error("Ошибка возведения в степень");
				}

				num.push(res);
				continue;
			}
		}
		double result = num.pop();
		if(!num.IsEmpty()) throw runtime_error("Ошибка: в стеке остались лишние числа");
		return result;
	}

	string post_to_inf() const {
		if (post.IsEmpty()) return "";
		int count = post.get_count();
		TStack<string> st(count + 1);

		for (int i = 0; i < count; i++) {
			Token curr = post[i];
			if (curr.type == Number || curr.type == Var)
				st.push(curr.str);
			else if (curr.type == UnOper)
				st.push("(-" + st.pop() + ")");
			else if (curr.type == Func)
				st.push(curr.str + "(" + st.pop() + ")");
			else if (curr.type == BinOper) {
				string r = st.pop();
				string l = st.pop();
				st.push("(" + l + " " + curr.str + " " + r + ")");
			}
		}return st.pop();
	}

	string get_infix() const { return infix; }
	string get_postfix() const { return postfix; }

	friend istream& operator>>(istream& in, Calculator& c) {
		string expr;
		getline(in, expr);
		c.set_expression(expr);
		return in;
	}

	friend ostream& operator<<(ostream& out, const Calculator& c) {
		out << "Инфиксная:   " << c.infix << "\n"
			<< "Постфиксная: " << c.postfix << "\n"
			<< "Обратно:     " << c.post_to_inf();
		return out;
	}
};

