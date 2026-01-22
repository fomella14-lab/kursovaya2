#include "pch.h"
#include "KompasBuilder.h"
#include <cmath>
#include "DrawKompas.cpp"
#include "CKompasSession.h"
#include "Building.h"

bool SaveDetail(const CString& savePath, ksDocument3DPtr doc)
{
    if (doc->SaveAs(savePath.GetString()) != VARIANT_TRUE) return false;

    return true;
}

void BuildSborkaInKompas(int tpsize, CString diam_param, int d, int d1, float d2, int rez1, float rez2, float D, int D1, int L_max, int B, int B1, int shaiba1, int shaiba2)
{

}


