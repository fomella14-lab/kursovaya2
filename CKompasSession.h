#pragma once
#include "pch.h" // чтобы были KompasObjectPtr, ksDocument3DPtr, ksPartPtr
#include <afxwin.h>

class CKompasSession
{
public:
    CKompasSession() = default;
    ~CKompasSession();

    // 1) Подключиться/запустить (один раз)
    bool EnsureStarted();

    // 2) Создать новый 3D документ и вернуть Part
    bool CreateNewPart(ksDocument3DPtr& outDoc3D, ksPartPtr& outPart);

    bool CreateNewAssembly(ksDocument3DPtr& outDoc3D, ksPartPtr& outPart);

private:
    bool m_needUninit = false;
    KompasObjectPtr m_kompas = nullptr;

    void ShowHr(LPCWSTR prefix, HRESULT hr);
};