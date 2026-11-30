#pragma once

#include <vector>
#include <string>
#include <istream>

using namespace std;

void merge(const vector<string> &L, int e, int m, int d, vector<string> &L_dest); //auxliar
void merge_sort(vector<string> &L_aux, int e, int d, vector<string> &L);

