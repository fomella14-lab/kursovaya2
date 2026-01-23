    #include "pch.h"
#include "CKompasSession.h"
#include <comdef.h>

CKompasSession g_KompasSession;

CKompasSession::~CKompasSession()
{
    if (m_needUninit)
        CoUninitialize();
}

void CKompasSession::ShowHr(LPCWSTR prefix, HRESULT hr)
{
    CString msg;
    msg.Format(L"%s HRESULT=0x%08X", prefix, (unsigned)hr);
    AfxMessageBox(msg);
}

bool CKompasSession::EnsureStarted()
{
    if (m_kompas != nullptr)
        return true; // уже есть

    HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    m_needUninit = SUCCEEDED(hr);

    // 1) пробуем подключиться к запущенному
    {
        IUnknown* punk = nullptr;
        hr = ::GetActiveObject(CLSID_Application, nullptr, &punk);
        if (SUCCEEDED(hr) && punk)
        {
            m_kompas = punk;
            punk->Release();
        }
    }

    // 2) если не нашли — запускаем
    if (m_kompas == nullptr)
    {
        hr = m_kompas.CreateInstance(CLSID_Application);
        if (FAILED(hr) || m_kompas == nullptr)
        {
            ShowHr(L"Не удалось запустить KOMPAS-3D.", hr);
            return false;
        }
    }

    m_kompas->PutVisible(VARIANT_TRUE);
    return true;
}

bool CKompasSession::CreateNewPart(ksDocument3DPtr& outDoc3D, ksPartPtr& outPart)
{
    outDoc3D = nullptr;
    outPart = nullptr;

    if (!EnsureStarted())
        return false;

    ksDocument3DPtr doc3D = m_kompas->Document3D();
    if (doc3D == nullptr)
    {
        AfxMessageBox(L"Document3D() вернул NULL.");
        return false;
    }

    if (!doc3D->Create(VARIANT_FALSE, VARIANT_TRUE))
    {
        AfxMessageBox(L"doc3D->Create(FALSE, TRUE) вернул FALSE.");
        return false;
    }

    ksPartPtr part = doc3D->GetPart(pTop_Part);
    if (part == nullptr)
    {
        AfxMessageBox(L"GetPart(pTop_Part) вернул NULL.");
        return false;
    }

    outDoc3D = doc3D;
    outPart = part;
    return true;
}


bool CKompasSession::CreateNewAssembly(ksDocument3DPtr& outDoc3D, ksPartPtr& outPart)
{
    outDoc3D = nullptr;
    outPart = nullptr;

    if (!EnsureStarted())
        return false;

    ksDocument3DPtr doc3D = m_kompas->Document3D();
    if (doc3D == nullptr)
    {
        AfxMessageBox(L"Document3D() вернул NULL.");
        return false;
    }
    // Создаём документ и гарантируем, что это именно сборка (не деталь).
    VARIANT_BOOL ok = doc3D->Create(VARIANT_FALSE, VARIANT_FALSE);
    if (ok == VARIANT_TRUE && doc3D->IsDetail() == VARIANT_TRUE)
    {
        doc3D->close();
        ok = doc3D->Create(VARIANT_FALSE, VARIANT_TRUE);
    }
    if (ok != VARIANT_TRUE || doc3D->IsDetail() == VARIANT_TRUE)
    {
        AfxMessageBox(L"Не удалось создать документ сборки (Create вернул деталь).");
        return false;
    }

    ksPartPtr part = doc3D->GetPart(pTop_Part);
    if (part == nullptr)
    {
        AfxMessageBox(L"GetPart(pTop_Part) вернул NULL (сборка).");
        return false;
    }

    outDoc3D = doc3D;
    outPart = part;
    return true;
}
