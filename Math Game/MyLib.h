#pragma once
#include<iostream>
#include<cstdlib>
using namespace std;


namespace MyLib{

	int RandomNumber(int from, int to) {
		int RandomN = rand() % (to - from + 1) + from;
		return RandomN;
	}

}