#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <fstream>
#include <iostream>

using namespace std;

struct ipSummary {
	string dateMonth;
	string dateDay;
	string dateTime;
	string port;
	string error;
};

class App
{
public:
	static void app();
};