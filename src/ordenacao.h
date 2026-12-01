#pragma once

#include <functional>
#include <istream>
#include <string>
#include <vector>

using namespace std;

void merge(const vector<string> &L, int e, int m, int d, vector<string> &L_dest); 
void merge_sort(vector<string> &L_aux, int e, int d, vector<string> &L);

void insertionSort(vector<string> &L, function<bool(const string &, const string &)> vemAntes);

bool menorOuIgualAlfabetico(const string& a, const string& b);
bool menorOuIgualData(const string& a, const string& b);
void intercalar(vector<string>& v, int ini, int meio, int fim, bool (*comp)(const string&, const string&));
void mergeSortRec(vector<string>& v, int ini, int fim, bool (*comp)(const string&, const string&));
void ordenarERemoverDuplicatas(vector<string>& v, bool ordenarComoData = false);