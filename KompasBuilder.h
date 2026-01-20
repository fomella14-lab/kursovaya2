
#pragma once
#include "pch.h"   // чтобы были CString, COM, kAPI smart pointers

bool BuildGaikaInKompas(int exec, int m, int d, const CString& thread, double D, double s, int l);
bool BuildShaibaInKompas(int d, int D, double s);