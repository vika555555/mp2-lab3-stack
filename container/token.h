#pragma once

#include <string>
#include <iostream>
using namespace std;

enum CalcTokenType { Number, Var, BinOper, UnOper, Func, OpenBr, CloseBr };

struct Token {
	CalcTokenType type;
	string str;
	double val;
	int prior;

	Token(): type(Number), str(""), val(0.0), prior(-1){}

	Token(CalcTokenType _type, string _str, double _val = 0.0): type(_type), str(_str),val(_val) {
		prior = getPrior(_type, _str);
	}

	static int getPrior(CalcTokenType t, const string& s) {
		if (t == OpenBr || t == CloseBr) return 0;
		if (t == BinOper) {
			if (s == "+" || s == "-") return 1;
			if (s == "*" || s == "/") return 2;
			if (s == "^") return 4;
		}
		if (t == UnOper) return 3;
		if (t == Func) return 5;
		return -1;
	}

	friend ostream& operator<<(ostream& out, const Token& t) {
		if (t.type == Number) out << t.val;
		else out << t.str;
		return out;
	}
};