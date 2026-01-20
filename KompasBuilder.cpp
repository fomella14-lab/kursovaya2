#include "pch.h"
#include "KompasBuilder.h"
#include <cmath>
static bool TryAddThreadOnCircularEdge(ksPartPtr part, ksEntityPtr edgeEntity,
    double length, double diam, double pitch)
{
    if (part == nullptr || edgeEntity == nullptr) return false;

    ksEdgeDefinitionPtr ed = edgeEntity->GetDefinition();
    if (ed == nullptr) return false;
    if (!ed->IsCircle()) return false;

    // две соседние грани у ребра
    IDispatchPtr facePlus = ed->GetAdjacentFace(VARIANT_TRUE);
    IDispatchPtr faceMinus = ed->GetAdjacentFace(VARIANT_FALSE);
    if (facePlus == nullptr || faceMinus == nullptr)
        return false;

    ksEntityPtr threadEnt = part->NewEntity(o3d_thread);
    if (threadEnt == nullptr) return false;

    ksThreadDefinitionPtr thDef = threadEnt->GetDefinition();
    if (thDef == nullptr) return false;

    // базовый объект — ребро
    if (!thDef->SetBaseObject(edgeEntity))
        return false;

    // скажем KOMPAS-у что мы явно задаём грани начала/конца
    thDef->PutfaceValue(VARIANT_TRUE);
    thDef->SetFaceBegin(facePlus);
    thDef->SetFaceEnd(faceMinus);

    // параметры резьбы
    thDef->PutautoDefinDr(VARIANT_FALSE);
    thDef->Putdr(diam);
    thDef->Putp(pitch);
    thDef->Putlength(length);

    // пробуем создать
    return threadEnt->Create() ? true : false;
}

static bool ParseThreadMetric(const CString& thread, double& outDiam, double& outPitch)
{
    CString t = thread;
    t.Trim();


    // ожидаем "M16x1" или "M16x1.5"
    if (t.IsEmpty()) return false;
    if (t[0] != L'M' && t[0] != L'm') return false;

    int posX = t.Find(L'x');
    if (posX < 0) return false;

    CString sD = t.Mid(1, posX - 1);
    CString sP = t.Mid(posX + 1);

    outDiam = _wtof(sD);
    outPitch = _wtof(sP);

    return (outDiam > 0.0 && outPitch > 0.0);
}

static void DrawHexagon2D(ksDocument2DPtr doc2d, double D)
{
    // Правильный шестиугольник через радиус описанной окружности R = D/2
    const double R = D * 0.5;

    // Повернём на 30°, чтобы были “плоские грани” горизонтально (как у гайки)
    const double a0 = 30.0 * 3.14159265358979323846 / 180.0;

    double x[6], y[6];
    for (int i = 0; i < 6; ++i)
    {
        double a = a0 + i * (60.0 * 3.14159265358979323846 / 180.0);
        x[i] = R * std::cos(a);
        y[i] = R * std::sin(a);
    }

    // 6 отрезков
    for (int i = 0; i < 6; ++i)
    {
        int j = (i + 1) % 6;
        doc2d->ksLineSeg(x[i], y[i], x[j], y[j], 1);
    }
}

static void DrawCircle2D(ksDocument2DPtr doc2d, double diameter)
{
    const double r = diameter * 0.5;
    doc2d->ksCircle(0.0, 0.0, r, 1);
}

static bool CreateSketchOnPlane(ksPartPtr part, ksEntityPtr plane,
    ksEntityPtr& outSketch, ksSketchDefinitionPtr& outSkDef, ksDocument2DPtr& outDoc2d)
{
    outSketch = part->NewEntity(o3d_sketch);
    if (outSketch == nullptr) return false;

    outSkDef = outSketch->GetDefinition();
    if (outSkDef == nullptr) return false;

    if (!outSkDef->SetPlane(plane)) return false;

    if (!outSketch->Create()) return false;

    outDoc2d = outSkDef->BeginEdit();
    if (outDoc2d == nullptr) return false;

    return true;
}
static bool AddThreadAutoOnLastCylinder(ksPartPtr part,
    double length, double diam, double pitch,
    int skipCircularEdgesFromEnd)
{
    ksEntityCollectionPtr edges = part->EntityCollection(o3d_edge);
    if (edges == nullptr) return false;

    long cnt = edges->GetCount();
    for (long i = cnt - 1; i >= 0; --i) // идём с конца
    {
        ksEntityPtr e = edges->GetByIndex(i);
        if (e == nullptr) continue;

        ksEdgeDefinitionPtr ed = e->GetDefinition();
        if (ed == nullptr) continue;

        if (!ed->IsCircle()) continue;

        // пропускаем первые N круговых рёбер
        if (skipCircularEdgesFromEnd > 0)
        {
            --skipCircularEdgesFromEnd;
            continue;
        }

        // пытаемся создать резьбу на "следующем" круговом ребре
        if (TryAddThreadOnCircularEdge(part, e, length, diam, pitch))
            return true;
    }

    return false;
}



static ksEntityPtr FindLastCircularEdge(ksPartPtr part)
{
    ksEntityCollectionPtr edges = part->EntityCollection(o3d_edge);
    if (edges == nullptr) return nullptr;

    ksEntityPtr lastCircleEdge = nullptr;

    long cnt = edges->GetCount();
    for (long i = 0; i < cnt; ++i)
    {
        ksEntityPtr e = edges->GetByIndex(i);
        if (e == nullptr) continue;

        ksEdgeDefinitionPtr ed = e->GetDefinition();
        if (ed == nullptr) continue;

        if (ed->IsCircle())
            lastCircleEdge = e; // запоминаем последнее
    }

    return lastCircleEdge;
}



static bool FinishSketch(ksSketchDefinitionPtr skDef)
{
    if (skDef == nullptr) return false;
    return skDef->EndEdit() ? true : false;
}

static bool BossExtrude(ksPartPtr part, ksEntityPtr sketch, double depth)
{
    ksEntityPtr boss = part->NewEntity(o3d_bossExtrusion);
    if (boss == nullptr) return false;

    ksBossExtrusionDefinitionPtr def = boss->GetDefinition();
    if (def == nullptr) return false;

    if (!def->SetSketch(sketch)) return false;

    // Выдавить "вперёд" на depth
    // etBlind должен быть определён после подключения 3D констант
    if (!def->SetSideParam(VARIANT_TRUE, etBlind, depth, 0.0, VARIANT_FALSE)) return false;

    return boss->Create() ? true : false;
}

static bool CutExtrude(ksPartPtr part, ksEntityPtr sketch, double depth)
{
    ksEntityPtr cut = part->NewEntity(o3d_cutExtrusion);
    if (cut == nullptr) return false;

    ksCutExtrusionDefinitionPtr def = cut->GetDefinition();
    if (def == nullptr) return false;

    if (!def->SetSketch(sketch)) return false;

    if (!def->SetSideParam(VARIANT_FALSE, etThroughAll, 0.0, 0.0, VARIANT_FALSE)) return false;

    return cut->Create() ? true : false;
}

static bool CreateOffsetPlaneXOY(ksPartPtr part, double offset, ksEntityPtr& outPlane)
{
    // Создаём смещённую плоскость от XOY на offset
    ksEntityPtr basePlane = part->GetDefaultEntity(o3d_planeXOY);
    if (basePlane == nullptr) return false;

    outPlane = part->NewEntity(o3d_planeOffset);
    if (outPlane == nullptr) return false;

    ksPlaneOffsetDefinitionPtr def = outPlane->GetDefinition();
    if (def == nullptr) return false;

    if (!def->SetPlane(basePlane)) return false;

    // ВАЖНО: у COM-свойств часто нет оператора "=", используем Put...
    // В вашей версии названия обычно в стиле Putoffset / Putdirection (как PutVisible)
    def->Putoffset(offset);
    def->Putdirection(VARIANT_TRUE);

    return outPlane->Create() ? true : false;
}

// -------------------- ОСНОВНАЯ ФУНКЦИЯ --------------------

bool BuildGaikaInKompas(int exec, int m, int d, const CString& thread, double D, double s, int l)
{
    HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    bool needUninit = SUCCEEDED(hr);

    // helper для красивого HRESULT
    auto ShowHr = [](LPCWSTR prefix, HRESULT hr)
        {
            CString msg;
            msg.Format(L"%s HRESULT=0x%08X", prefix, (unsigned)hr);
            AfxMessageBox(msg);
        };

    KompasObjectPtr kompas;

    try
    {
        // 1) Сначала пытаемся подключиться к уже запущенному KOMPAS
        {
            IUnknown* punk = nullptr;
            hr = ::GetActiveObject(CLSID_Application, nullptr, &punk);
            if (SUCCEEDED(hr) && punk)
            {
                kompas = punk;
                punk->Release();
            }
        }

        // 2) Если не нашли запущенный — запускаем новый
        if (kompas == nullptr)
        {
            hr = kompas.CreateInstance(CLSID_Application);
            if (FAILED(hr) || kompas == nullptr)
            {
                ShowHr(L"Не удалось запустить KOMPAS-3D (CreateInstance).", hr);
                if (needUninit) CoUninitialize();
                return false;
            }
        }

        kompas->PutVisible(VARIANT_TRUE);

        // 3) Получаем объект 3D документа
        ksDocument3DPtr doc3D = kompas->Document3D();
        if (doc3D == nullptr)
        {
            AfxMessageBox(L"Document3D() вернул NULL.");
            if (needUninit) CoUninitialize();
            return false;
        }

        // 4) Создаём новый 3D документ
        if (!doc3D->Create(VARIANT_FALSE, VARIANT_TRUE))
        {
            AfxMessageBox(L"doc3D->Create(FALSE, TRUE) вернул FALSE (3D-документ не создан).");
            if (needUninit) CoUninitialize();
            return false;
        }

        ksPartPtr part = doc3D->GetPart(pTop_Part);
        if (part == nullptr)
        {
            AfxMessageBox(L"GetPart(pTop_Part) вернул NULL.");
            if (needUninit) CoUninitialize();
            return false;
        }


        // -------------------- ШАГИ ПОСТРОЕНИЯ --------------------
        if (exec == 1) 
        {
            // Базовая плоскость XOY
            ksEntityPtr planeXOY = part->GetDefaultEntity(o3d_planeXOY);
            if (planeXOY == nullptr)
            {
                AfxMessageBox(L"Не удалось получить плоскость XOY.");
                if (needUninit) CoUninitialize();
                return false;
            }

            // 1) Эскиз шестигранника на XOY
            ksEntityPtr sketchHex;
            ksSketchDefinitionPtr skDefHex;
            ksDocument2DPtr doc2dHex;

            if (!CreateSketchOnPlane(part, planeXOY, sketchHex, skDefHex, doc2dHex))
            {
                AfxMessageBox(L"Не удалось создать эскиз шестигранника.");
                if (needUninit) CoUninitialize();
                return false;
            }

            DrawHexagon2D(doc2dHex, D);

            if (!FinishSketch(skDefHex))
            {
                AfxMessageBox(L"Не удалось завершить эскиз шестигранника.");
                if (needUninit) CoUninitialize();
                return false;
            }

            // 2) Выдавливание шестигранника на l*0.3
            const double depthHex = l * 0.3;
            if (!BossExtrude(part, sketchHex, depthHex))
            {
                AfxMessageBox(L"Не удалось выдавить шестигранник.");
                if (needUninit) CoUninitialize();
                return false;
            }

            // 3) Смещённая плоскость на верх шестигранника (XOY + depthHex)
            ksEntityPtr planeTopHex;
            if (!CreateOffsetPlaneXOY(part, depthHex, planeTopHex))
            {
                AfxMessageBox(L"Не удалось создать смещённую плоскость для цилиндра.");
                if (needUninit) CoUninitialize();
                return false;
            }

            // 3) Эскиз окружности диаметром m на этой плоскости
            ksEntityPtr sketchCyl;
            ksSketchDefinitionPtr skDefCyl;
            ksDocument2DPtr doc2dCyl;

            if (!CreateSketchOnPlane(part, planeTopHex, sketchCyl, skDefCyl, doc2dCyl))
            {
                AfxMessageBox(L"Не удалось создать эскиз окружности (m).");
                if (needUninit) CoUninitialize();
                return false;
            }

            DrawCircle2D(doc2dCyl, (double)m);

            if (!FinishSketch(skDefCyl))
            {
                AfxMessageBox(L"Не удалось завершить эскиз окружности (m).");
                if (needUninit) CoUninitialize();
                return false;
            }

            // 4) Выдавливание окружности на l*0.7
            const double depthCyl = l * 0.7;
            if (!BossExtrude(part, sketchCyl, depthCyl))
            {
                AfxMessageBox(L"Не удалось выдавить цилиндр.");
                if (needUninit) CoUninitialize();
                return false;
            }

            // 5) Резьба 

            double thDiam = 0.0, thPitch = 0.0;
            if (!ParseThreadMetric(thread, thDiam, thPitch))
            {
                AfxMessageBox(L"Неверный формат резьбы. Пример: M16×1");
            }
            else
            {
                if (!AddThreadAutoOnLastCylinder(part, l * 0.6, thDiam, thPitch, 2))
                    AfxMessageBox(L"Не удалось создать резьбу: не найдено подходящее ребро/грани.");
            }

            // 6) Отверстие диаметром d на всю длину l
            // Эскиз на XOY
            ksEntityPtr sketchHole;
            ksSketchDefinitionPtr skDefHole;
            ksDocument2DPtr doc2dHole;

            if (!CreateSketchOnPlane(part, planeXOY, sketchHole, skDefHole, doc2dHole))
            {
                AfxMessageBox(L"Не удалось создать эскиз отверстия (d).");
                if (needUninit) CoUninitialize();
                return false;
            }

            DrawCircle2D(doc2dHole, (double)d);

            if (!FinishSketch(skDefHole))
            {
                AfxMessageBox(L"Не удалось завершить эскиз отверстия (d).");
                if (needUninit) CoUninitialize();
                return false;
            }

            if (!CutExtrude(part, sketchHole, l + 1))
            {
                AfxMessageBox(L"Не удалось вырезать отверстие.");
                if (needUninit) CoUninitialize();
                return false;
            }

            // Всё ок
            if (needUninit) CoUninitialize();
            return true;
        }
        else if (exec == 2);
        {
            // Базовая плоскость XOY
            ksEntityPtr planeXOY = part->GetDefaultEntity(o3d_planeXOY);
            if (planeXOY == nullptr) return false;

            // --- 1) Шестигранник (у вас уже есть DrawHexagon2D + CreateSketchOnPlane) ---
            ksEntityPtr sketchHex;
            ksSketchDefinitionPtr skDefHex;
            ksDocument2DPtr doc2dHex;

            if (!CreateSketchOnPlane(part, planeXOY, sketchHex, skDefHex, doc2dHex)) return false;
            DrawHexagon2D(doc2dHex, D);
            if (!FinishSketch(skDefHex)) return false;

            // --- 2) Выдавливание шестигранника на l*0.3 ---
            const double depthHex = l * 0.3;
            if (!BossExtrude(part, sketchHex, depthHex)) return false;

            // --- 3) Окружность диаметра D на торце шестигранника ---
            ksEntityPtr plane1;
            if (!CreateOffsetPlaneXOY(part, depthHex, plane1)) return false;

            ksEntityPtr sketchD;
            ksSketchDefinitionPtr skDefD;
            ksDocument2DPtr doc2dD;

            if (!CreateSketchOnPlane(part, plane1, sketchD, skDefD, doc2dD)) return false;
            DrawCircle2D(doc2dD, D);
            if (!FinishSketch(skDefD)) return false;

            // --- 4) Выдавливание D на l*0.1 ---
            const double depthD = l * 0.1;
            if (!BossExtrude(part, sketchD, depthD)) return false;

            // --- 5) Окружность диаметра m на новом торце ---
            ksEntityPtr plane2;
            if (!CreateOffsetPlaneXOY(part, depthHex + depthD, plane2)) return false;

            ksEntityPtr sketchM;
            ksSketchDefinitionPtr skDefM;
            ksDocument2DPtr doc2dM;

            if (!CreateSketchOnPlane(part, plane2, sketchM, skDefM, doc2dM)) return false;
            DrawCircle2D(doc2dM, (double)m);
            if (!FinishSketch(skDefM)) return false;

            // --- 6) Выдавливание m на l*0.5 ---
            const double depthM = l * 0.5;
            if (!BossExtrude(part, sketchM, depthM)) return false;

            // --- 7) Внешняя резьба на l*0.4 на последнем цилиндре ---
            double thDiam = 0.0, thPitch = 0.0;
            if (!ParseThreadMetric(thread, thDiam, thPitch))
                return false;

            // ВАЖНО: используем ваш рабочий авто-поиск ребра,
            // и берем "следующее ребро цилиндра" => skip = 1
            if (!AddThreadAutoOnLastCylinder(part, l * 0.4, thDiam, thPitch, 1))
                return false;

            // --- 8) Окружность диаметра (m - шаг резьбы) ---
            // В ваших словах нет операции после построения окружности,
            // поэтому делаю наиболее логичное: ДОБАВИТЬ маленькую ступеньку (выдавить) на l*0.1
            // Если вам нужно НЕ выдавливание, а например вырез/канавка — скажете, я поменяю.
            const double smallDiam = (double)m - thPitch;
            if (smallDiam > 0.1)
            {
                ksEntityPtr plane3;
                if (!CreateOffsetPlaneXOY(part, depthHex + depthD + depthM, plane3)) return false;

                ksEntityPtr sketchSmall;
                ksSketchDefinitionPtr skDefSmall;
                ksDocument2DPtr doc2dSmall;

                if (!CreateSketchOnPlane(part, plane3, sketchSmall, skDefSmall, doc2dSmall)) return false;
                DrawCircle2D(doc2dSmall, smallDiam);
                if (!FinishSketch(skDefSmall)) return false;

                // выдавим на l*0.1 (можете поменять длину)
                if (!BossExtrude(part, sketchSmall, l * 0.1)) return false;
            }

            // --- 9) Отверстие диаметром d на всю длину (от XOY) ---
            ksEntityPtr sketchHole;
            ksSketchDefinitionPtr skDefHole;
            ksDocument2DPtr doc2dHole;

            if (!CreateSketchOnPlane(part, planeXOY, sketchHole, skDefHole, doc2dHole)) return false;
            DrawCircle2D(doc2dHole, (double)d);
            if (!FinishSketch(skDefHole)) return false;

            // режем на l+1 (как вы просили)
            if (!CutExtrude(part, sketchHole, l + 1.0)) return false;

            return true;
            }
        
    }
    catch (const _com_error& e)
    {
        CString msg;
        msg.Format(L"COM ошибка: %s (HRESULT=0x%08X)", e.ErrorMessage(), (unsigned)e.Error());
        AfxMessageBox(msg);
        if (needUninit) CoUninitialize();
        return false;
    }
    catch (...)
    {
        AfxMessageBox(L"Неизвестная ошибка при работе с KOMPAS.");
        if (needUninit) CoUninitialize();
        return false;
    }
}