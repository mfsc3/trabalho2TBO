#pragma once

#include <functional>
#include <istream>
#include <string>
#include <vector>

using namespace std;

void merge(const vector<string> &L, int e, int m, int d, vector<string> &L_dest); 
void merge_sort(vector<string> &L_aux, int e, int d, vector<string> &L);

void insertionSort(vector<string> &L, function<bool(const string &, const string &)> vemAntes);
