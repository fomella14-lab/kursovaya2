
#pragma once
#include "pch.h"  
#include <afx.h>

bool BuildGaikaInKompas(int exec, int m, int d, const CString& thread, double D, double s, int l, bool sborka);
bool BuildGaikaInKompas(int exec, int m, int d, const CString& thread, double D, double s, int l, bool sborka, ksDocument3DPtr& outDoc3D);

bool BuildShaibaInKompas(int d, int D, double s, bool sborka);
bool BuildShaibaInKompas(int d, int D, double s, bool sborka, ksDocument3DPtr& outDoc3D);

bool BuildGnezdoInKompas(CString thread, int d, double d1, int d2, int D, int D1, int D2, int B1, int l, int int_thread, bool sborka);
bool BuildGnezdoInKompas(CString thread, int d, double d1, int d2, int D, int D1, int D2, int B1, int l, int int_thread, bool sborka, ksDocument3DPtr& outDoc3D);