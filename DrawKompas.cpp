#include "pch.h"
#include "KompasBuilder.h"
#include <cmath>
static bool TryAddThreadOnCircularEdge(ksPartPtr part, ksEntityPtr edgeEntity, double length, double diam, double pitch)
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
