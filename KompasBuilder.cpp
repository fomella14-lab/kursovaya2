#include "pch.h"
#include "KompasBuilder.h"
#include <cmath>
#include "DrawKompas.cpp"
#include "CKompasSession.h"

extern CKompasSession g_KompasSession;

static void NameEntity(ksEntityPtr ent, const wchar_t* newName)
{
    if (!ent) return;
    ent->Putname(_bstr_t(newName));
}

bool BuildGaikaInKompas(int exec, int m, int d, const CString& thread, double D, double s, int l, bool sborka)
{
    ksDocument3DPtr dummy;
    return BuildGaikaInKompas(exec, m, d, thread, D, s, l, sborka, dummy);
}

bool BuildGnezdoInKompas(CString thread, int d, double d1, int d2, int D, int D1, int D2, int B1, int l, int int_thread, bool sborka)
{
    ksDocument3DPtr dummy;
    return BuildGnezdoInKompas(thread, d, d1, d2, D, D1, D2, B1, l, int_thread, sborka, dummy);
}

bool BuildShaibaInKompas(int d, int D, double s, bool sborka)
{
    ksDocument3DPtr dummy;
    return BuildShaibaInKompas(d, D, s, sborka, dummy);
}

bool BuildShaibaInKompas(int d, int D, double s, bool sborka, ksDocument3DPtr& outDoc3D)
{
    ksDocument3DPtr doc3D;
    ksPartPtr part;

    if (!g_KompasSession.CreateNewPart(doc3D, part))
    {
        AfxMessageBox(L"Не удалось создать 3D-документ через сессию KOMPAS.");
        return false;
    }

    // Плоскость XOY
    ksEntityPtr planeXOY = part->GetDefaultEntity(o3d_planeXOY);
    if (!planeXOY)
    {
        AfxMessageBox(L"Не удалось получить плоскость XOY.");
        return false;
    }

    // 2) Окружность диаметром D
    ksEntityPtr sketchOuter;
    ksSketchDefinitionPtr skDefOuter;
    ksDocument2DPtr doc2dOuter;

    if (!CreateSketchOnPlane(part, planeXOY, sketchOuter, skDefOuter, doc2dOuter))
    {
        AfxMessageBox(L"Не удалось создать эскиз внешней окружности.");
        return false;
    }

    DrawCircle2D(doc2dOuter, D);

    if (!FinishSketch(skDefOuter))
    {
        AfxMessageBox(L"Не удалось завершить эскиз внешней окружности.");
        return false;
    }

    // 3) Выдавить на s
    if (!BossExtrude(part, sketchOuter, s))
    {
        AfxMessageBox(L"Не удалось выдавить цилиндр.");
        return false;
    }

    // 4) Отверстие Ød через всё (делаем вырез глубиной s+1, как ты уже используешь)
    ksEntityPtr sketchHole;
    ksSketchDefinitionPtr skDefHole;
    ksDocument2DPtr doc2dHole;

    if (!CreateSketchOnPlane(part, planeXOY, sketchHole, skDefHole, doc2dHole))
    {
        AfxMessageBox(L"Не удалось создать эскиз отверстия.");
        return false;
    }

    DrawCircle2D(doc2dHole, (double)d);

    if (!FinishSketch(skDefHole))
    {
        AfxMessageBox(L"Не удалось завершить эскиз отверстия.");
        return false;
    }

    if (!CutExtrude(part, sketchHole, s + 1.0))
    {
        AfxMessageBox(L"Не удалось сделать отверстие.");
        return false;
    }


    ksEntityCollectionPtr faces = part->EntityCollection(o3d_face);
    int cnt = faces->GetCount();
    ksEntityPtr lastFace = faces ? ksEntityPtr(faces->GetByIndex(cnt - 2)) : nullptr;
    lastFace->Putname(L"sh_gr_verh");
    lastFace->Update();

    lastFace = faces ? ksEntityPtr(faces->GetByIndex(cnt - 4)) : nullptr;
    lastFace->Putname(L"sh_gr_niz");
    lastFace->Update();

    ksSelectionMngPtr sel = doc3D->GetSelectionMng();
    sel->Select(lastFace);

    lastFace = faces ? ksEntityPtr(faces->GetByIndex(cnt - 3)) : nullptr;
    lastFace->Putname(L"sh_soo");
    lastFace->Update();



    if (sborka == true) outDoc3D = doc3D;
    return true;
}

bool BuildGaikaInKompas(int exec, int m, int d, const CString& thread,
    double D, double s, int l, bool sborka, ksDocument3DPtr& outDoc3D)
{
    ksDocument3DPtr doc3D;
    ksPartPtr part;

    // === ПОЛУЧАЕМ PART ЧЕРЕЗ ГЛОБАЛЬНУЮ СЕССИЮ ===
    if (!g_KompasSession.CreateNewPart(doc3D, part))
    {
        AfxMessageBox(L"Не удалось создать 3D-документ через сессию KOMPAS.");
        return false;
    }

    //исполнение 1
    if (exec == 1)
    {
        ksEntityPtr planeXOY = part->GetDefaultEntity(o3d_planeXOY);
        if (!planeXOY) return false;

        ksEntityPtr sketchHex;
        ksSketchDefinitionPtr skDefHex;
        ksDocument2DPtr doc2dHex;

        if (!CreateSketchOnPlane(part, planeXOY, sketchHex, skDefHex, doc2dHex)) return false;
        DrawHexagon2D(doc2dHex, D);
        if (!FinishSketch(skDefHex)) return false;

        if (!BossExtrude(part, sketchHex, l * 0.3)) return false;

        ksEntityPtr planeTop;
        if (!CreateOffsetPlaneXOY(part, l * 0.3, planeTop)) return false;

        ksEntityPtr sketchCyl;
        ksSketchDefinitionPtr skDefCyl;
        ksDocument2DPtr doc2dCyl;

        if (!CreateSketchOnPlane(part, planeTop, sketchCyl, skDefCyl, doc2dCyl)) return false;
        DrawCircle2D(doc2dCyl, (double)m);
        if (!FinishSketch(skDefCyl)) return false;

        if (!BossExtrude(part, sketchCyl, l * 0.7)) return false;

        double thDiam = 0.0, thPitch = 0.0;
        if (ParseThreadMetric(thread, thDiam, thPitch))
        {
            AddThreadAutoOnLastCylinder(part, l * 0.6, thDiam, thPitch, 2);
        }

        ksEntityPtr sketchHole;
        ksSketchDefinitionPtr skDefHole;
        ksDocument2DPtr doc2dHole;

        if (!CreateSketchOnPlane(part, planeXOY, sketchHole, skDefHole, doc2dHole)) return false;
        DrawCircle2D(doc2dHole, (double)d);
        if (!FinishSketch(skDefHole)) return false;

        if (!CutExtrude(part, sketchHole, l + 1.0)) return false;

        ksEntityCollectionPtr faces = part->EntityCollection(o3d_face);
        int cnt = faces->GetCount();
        ksEntityPtr lastFace = faces ? ksEntityPtr(faces->GetByIndex(7)) : nullptr;
        lastFace->Putname(L"gaika_gr");
        lastFace->Update();



        lastFace = faces ? ksEntityPtr(faces->GetByIndex(cnt - 2)) : nullptr;
        lastFace->Putname(L"gaika_soo");
        lastFace->Update();


        ksSelectionMngPtr sel = doc3D->GetSelectionMng();
        sel->Select(lastFace);

        part->Update();
        doc3D->RebuildDocument();

        if (sborka == true) outDoc3D = doc3D;

        return true;
    }

    //исполнение 2
    if (exec == 2)
    {
        ksEntityPtr planeXOY = part->GetDefaultEntity(o3d_planeXOY);
        if (!planeXOY) return false;

        ksEntityPtr sketchHex;
        ksSketchDefinitionPtr skDefHex;
        ksDocument2DPtr doc2dHex;

        if (!CreateSketchOnPlane(part, planeXOY, sketchHex, skDefHex, doc2dHex)) return false;
        DrawHexagon2D(doc2dHex, D);
        if (!FinishSketch(skDefHex)) return false;

        double z = 0.0;

        if (!BossExtrude(part, sketchHex, l * 0.3)) return false;
        z += l * 0.3;

        ksEntityPtr plane1;
        if (!CreateOffsetPlaneXOY(part, z, plane1)) return false;

        ksEntityPtr sketchD;
        ksSketchDefinitionPtr skDefD;
        ksDocument2DPtr doc2dD;

        if (!CreateSketchOnPlane(part, plane1, sketchD, skDefD, doc2dD)) return false;
        DrawCircle2D(doc2dD, D);
        if (!FinishSketch(skDefD)) return false;

        if (!BossExtrude(part, sketchD, l * 0.1)) return false;
        z += l * 0.1;

        ksEntityPtr plane2;
        if (!CreateOffsetPlaneXOY(part, z, plane2)) return false;

        ksEntityPtr sketchM;
        ksSketchDefinitionPtr skDefM;
        ksDocument2DPtr doc2dM;

        if (!CreateSketchOnPlane(part, plane2, sketchM, skDefM, doc2dM)) return false;
        DrawCircle2D(doc2dM, (double)m);
        if (!FinishSketch(skDefM)) return false;

        if (!BossExtrude(part, sketchM, l * 0.5)) return false;
        z += l * 0.5;

        double thDiam = 0.0, thPitch = 0.0;
        if (ParseThreadMetric(thread, thDiam, thPitch))
        {
            AddThreadAutoOnLastCylinder(part, l * 0.4, thDiam, thPitch, 1);
        }

        ksEntityPtr sketchHole;
        ksSketchDefinitionPtr skDefHole;
        ksDocument2DPtr doc2dHole;

        if (!CreateSketchOnPlane(part, planeXOY, sketchHole, skDefHole, doc2dHole)) return false;
        DrawCircle2D(doc2dHole, (double)d);
        if (!FinishSketch(skDefHole)) return false;

        if (!CutExtrude(part, sketchHole, l + 1.0)) return false;

        ksEntityCollectionPtr faces = part->EntityCollection(o3d_face);
        int cnt = faces->GetCount();
        ksEntityPtr lastFace = faces ? ksEntityPtr(faces->GetByIndex(6)) : nullptr;
        lastFace->Putname(L"gaika_gr");
        lastFace->Update();

        lastFace = faces ? ksEntityPtr(faces->GetByIndex(cnt - 2)) : nullptr;
        lastFace->Putname(L"gaika_soo");
        lastFace->Update();

        ksSelectionMngPtr sel = doc3D->GetSelectionMng();
        sel->Select(lastFace);

        part->Update();
        doc3D->RebuildDocument();

        if (sborka == true) outDoc3D = doc3D;

        return true;
    }

}





static ksEntityPtr FindLargestPlanarFace(ksPartPtr part)
{
    if (!part) return nullptr;

    // Обычно так получают коллекцию граней:
    ksEntityCollectionPtr faces = part->EntityCollection(o3d_face);
    if (!faces) return nullptr;

    ksEntityPtr bestFace = nullptr;
    double bestArea = -1.0;

    const long n = faces->GetCount();
    for (long i = 0; i < n; ++i)
    {
        ksEntityPtr faceEnt = faces->GetByIndex(i);
        if (!faceEnt) continue;

        ksFaceDefinitionPtr fdef = faceEnt->GetDefinition();
        if (!fdef) continue;

        if (fdef->IsPlanar() != VARIANT_TRUE) continue;

        // area: можно взять GetArea(0) — битовая маска, 0 обычно ок
        const double area = fdef->GetArea(0);
        if (area > bestArea)
        {
            bestArea = area;
            bestFace = faceEnt; // это и есть entity грани
        }
    }

    return bestFace;
}

static bool DrawHex_Cyclic_3a3b_VerticalSides(ksDocument2DPtr doc2d, double D2, double B1)
{
    const double PI = 3.14159265358979323846;
    double R = D2 / 2.0;

    if (R <= 0.0) return false;
    if (B1 <= 0.0 ||  B1 >= 2.0 * R) return false; // хорда не может быть >= диаметра

    // Центральный угол theta между вершинами 0 и 3: B1 = 2R sin(theta/2)
    double theta = 2.0 * asin(B1 / (2.0 * R)); // рад
    double thetaDeg = theta * 180.0 / PI;

    // Для чередования a,b,a,b,a,b и условия alpha+beta=120:
    // thetaDeg = alpha + 120  => alpha = thetaDeg - 120
    double alphaDeg = thetaDeg - 120.0;
    if (alphaDeg <= 0.1 || alphaDeg >= 119.9)
        return false;

    double betaDeg = 120.0 - alphaDeg;

    // Чтобы стороны 1-2 и 4-5 стали вертикальными,
    // задаём стартовый угол так, чтобы вершины 0 и 3 были симметричны относительно оси X.
    // Берём вершину 0 на угле -theta/2, вершину 3 на +theta/2 (симметрия по X)
    // Тогда пары вершин зеркальны и две стороны выходят вертикальными.
    double angDeg[6];
    angDeg[0] = -thetaDeg / 2.0;
    angDeg[1] = angDeg[0] + alphaDeg;
    angDeg[2] = angDeg[1] + betaDeg;
    angDeg[3] = angDeg[2] + alphaDeg;
    angDeg[4] = angDeg[3] + betaDeg;
    angDeg[5] = angDeg[4] + alphaDeg;

    double x[6], y[6];
    for (int i = 0; i < 6; ++i)
    {
        double a = angDeg[i] * PI / 180.0;
        x[i] = R * cos(a);
        y[i] = R * sin(a);
    }

    // Рисуем контур
    for (int i = 0; i < 6; ++i)
    {
        int j = (i + 1) % 6;
        doc2d->ksLineSeg(x[i], y[i], x[j], y[j], 1);
    }

    return true;
}

// ------------------------------------------------------------
// 2) 3 отверстия на болтовом круге ØD1, НО повернутые на 180°
//    Было: (R,0), (R*cos120, R*sin120), (R*cos120, -R*sin120)
//    После 180°: (-R,0), (-x,-y), (-x, y)
// ------------------------------------------------------------
static void Draw3HolesOnBoltCircle180(ksDocument2DPtr doc2d, double D1, double holeDiam)
{
    const double PI = 3.14159265358979323846;
    double R = D1 / 2.0;

    // первое отверстие на -X
    doc2d->ksCircle(-R, 0.0, holeDiam / 2.0, 1);

    // два симметричных
    double ang = 120.0 * PI / 180.0;
    double x = R * cos(ang);
    double y = R * sin(ang);
    // поворот 180° => (x,y)->(-x,-y)
    doc2d->ksCircle(-x, -y, holeDiam / 2.0, 1);
    // третье было (x,-y) -> (-x, y)
    doc2d->ksCircle(-x, y, holeDiam / 2.0, 1);
}
static bool CreateCutExtrudeThroughAll(ksPartPtr part, ksEntityPtr sketch, VARIANT_BOOL dir)
{
    if (!part || !sketch) return false;

    ksEntityPtr cut = part->NewEntity(o3d_cutExtrusion);
    if (!cut) return false;

    ksCutExtrusionDefinitionPtr def = cut->GetDefinition();
    if (!def) return false;

    if (!def->SetSketch(sketch)) return false;

    // если включить "в обе стороны", dir игнорируется
    if (!def->SetSideParam(dir, etThroughAll, 0.0, 0.0, VARIANT_FALSE)) return false;

    return cut->Create() == VARIANT_TRUE;
}

static bool CutExtrudeThroughAll(ksPartPtr part, ksEntityPtr sketch, VARIANT_BOOL dir)
{
    return CreateCutExtrudeThroughAll(part, sketch, dir);
}

// Вырезание "на глубину" (для зенковки)
static bool CreateCutExtrudeBlind(ksPartPtr part, ksEntityPtr sketch, double depth, VARIANT_BOOL side1)
{
    //if (!part || !sketch || depth <= 0.0) return false;

    ksEntityPtr cut = part->NewEntity(o3d_cutExtrusion);
    if (!cut) return false;

    ksCutExtrusionDefinitionPtr def = cut->GetDefinition();
    if (!def) return false;

    if (!def->SetSketch(sketch)) return false;

    //if (!def->SetSideParam(side1, etBlind, depth, 0.0, VARIANT_FALSE)) return false;
    def->SetSideParam(side1, etBlind, depth, 0.0, VARIANT_FALSE);

    return cut->Create() == VARIANT_TRUE;
}

static bool CutExtrudeBlind(ksPartPtr part, ksEntityPtr sketch, double depth, VARIANT_BOOL dir)
{
    return CreateCutExtrudeBlind(part, sketch, depth, dir);
}


static bool CutThroughAll_AutoDir(ksPartPtr part, ksEntityPtr sketch)
{
    if (CutExtrudeThroughAll(part, sketch, VARIANT_TRUE))  return true;
    if (CutExtrudeThroughAll(part, sketch, VARIANT_FALSE)) return true;
    return false;
}

static bool CutBlind_AutoDir(ksPartPtr part, ksEntityPtr sketch, double depth)
{
    if (CutExtrudeBlind(part, sketch, depth, VARIANT_TRUE))  return true;
    if (CutExtrudeBlind(part, sketch, depth, VARIANT_FALSE)) return true;
    return false;
}



bool BuildGnezdoInKompas(CString thread, int d, double d1, int d2, int D, int D1, int D2, int B1, int l, int int_thread, bool sborka, ksDocument3DPtr& outDoc3D)
{
    VARIANT_BOOL po_z = VARIANT_FALSE;
    VARIANT_BOOL protiv_z = VARIANT_TRUE;

    ksDocument3DPtr doc3D;
    ksPartPtr part;
    if (!g_KompasSession.CreateNewPart(doc3D, part))
    {
        AfxMessageBox(L"Не удалось создать 3D-документ через сессию KOMPAS.");
        return false;
    }

    // Базовая плоскость XOY
    ksEntityPtr planeXOY = part->GetDefaultEntity(o3d_planeXOY);
    if (!planeXOY)
    {
        AfxMessageBox(L"Не удалось получить плоскость XOY.");
        return false;
    }

    // Простые проверки, чтобы не получать мусор
    if (D2 <= 0 || B1 <= 0 || D1 <= 0 ||  d1 <= 0 || d2 <= 0)
    {
        AfxMessageBox(L"Некорректные размеры (нулевые/отрицательные).");
        return false;
    }
    if (B1 >= D2)
    {
        AfxMessageBox(L"B1 должно быть меньше D2 (иначе хорда на окружности невозможна).");
        return false;
    }
    if (d1 >= d2)
    {
        AfxMessageBox(L"Зенковка должна быть больше отверстия: d2 > d1.");
        return false;
    }

    // -------------------- ШАГ 1-2: ЭСКИЗ (ТОЛЬКО МНОГОУГОЛЬНИК!) --------------------
    ksEntityPtr sketchBase;
    ksSketchDefinitionPtr skDefBase;
    ksDocument2DPtr doc2dBase;

    if (!CreateSketchOnPlane(part, planeXOY, sketchBase, skDefBase, doc2dBase))
    {
        AfxMessageBox(L"Не удалось создать эскиз основания.");
        return false;
    }

    // НЕ рисуем окружность ØD2, иначе выдавится круг.
    // ШАГ 2: неправильный шестиугольник, вершины на ØD2, две стороны вертикальные
    if (!DrawHex_Cyclic_3a3b_VerticalSides(doc2dBase, (double)D2, (double)B1))
    {
        AfxMessageBox(L"Не удалось построить неправильный шестиугольник. Проверь D2 и B1.");
        return false;
    }

    if (!FinishSketch(skDefBase))
    {
        AfxMessageBox(L"Не удалось завершить эскиз основания.");
        return false;
    }

    // -------------------- ШАГ 3: ВЫДАВЛИВАНИЕ НА 3 --------------------
    const double h = 3.0;
    if (!BossExtrude(part, sketchBase, h))
    {
        AfxMessageBox(L"Не удалось выдавить основание.");
        return false;
    }

    // -------------------- ШАГ 4: 3 ОТВЕРСТИЯ + ЗЕНКОВКА --------------------

    // 4.1) Отверстия Ød1 (сквозь)
    //ksEntityPtr planeXOY = part->GetDefaultEntity(o3d_planeXOY);
    ksEntityPtr planeTop;
    if (!CreateOffsetPlaneXOY(part, h, planeTop, VARIANT_FALSE))
    {
        AfxMessageBox(L"Не удалось создать верхнюю плоскость.");
        return false;
    }
    ksEntityPtr topFace = planeXOY;
    if (!topFace)
    {
        AfxMessageBox(L"Не удалось найти плоскую грань для эскиза.");
        return false;
    }

    ksEntityPtr sketchHoles;
    ksSketchDefinitionPtr skDefHoles;
    ksDocument2DPtr doc2dHoles;

    if (!CreateSketchOnPlane(part, planeXOY, sketchHoles, skDefHoles, doc2dHoles))
    {
        AfxMessageBox(L"Не удалось создать эскиз на грани.");
        return false;
    }

    Draw3HolesOnBoltCircle180(doc2dHoles, (double)D1, (double)d1);

    if (!FinishSketch(skDefHoles))
    {
        AfxMessageBox(L"Не удалось завершить эскиз отверстий.");
        return false;
    }
    if (!CutExtrudeThroughAll(part, sketchHoles, VARIANT_FALSE))
    //if (!CutThroughAll_AutoDir(part, sketchHoles))
    {
        AfxMessageBox(L"Не удалось вырезать отверстия Ød1.");
        return false;
    }

    // 4.2) Зенковка Ød2 (неглубоко сверху)
    ksEntityPtr sketchCsk;
    ksSketchDefinitionPtr skDefCsk;
    ksDocument2DPtr doc2dCsk;

    if (!CreateSketchOnPlane(part, planeXOY, sketchCsk, skDefCsk, doc2dCsk))
    {
        AfxMessageBox(L"Не удалось создать эскиз зенковки.");
        return false;
    }

    Draw3HolesOnBoltCircle180(doc2dCsk, (double)D1, (double)d2);

    if (!FinishSketch(skDefCsk))
    {
        AfxMessageBox(L"Не удалось завершить эскиз зенковки.");
        return false;
    }

    const double cskDepth = 1.5; // если надо - меняй
    if (!CreateCutExtrudeBlind(part, sketchCsk, cskDepth, VARIANT_FALSE))
    {
        AfxMessageBox(L"Не удалось выполнить зенковку Ød2.");
        return false;
    }


    if (D <= 0 || l <= 0)
    {
        AfxMessageBox(L"Некорректные размеры для пункта 1: D и l должны быть > 0.");
        return false;
    }

    // 1) Создаём плоскость на высоте h=3 (верх основания)
    /*ksEntityPtr planeAtTop;
    if (!CreateOffsetPlaneXOY(part, h, planeAtTop, VARIANT_TRUE))
    {
        AfxMessageBox(L"Не удалось создать плоскость на верхней поверхности (offset h).");
        return false;
    }*/

    // 2) Эскиз на этой плоскости
    ksEntityPtr sketchBossD;
    ksSketchDefinitionPtr skDefBossD;
    ksDocument2DPtr doc2dBossD;

    if (!CreateSketchOnPlane(part, planeXOY, sketchBossD, skDefBossD, doc2dBossD))
    {
        AfxMessageBox(L"Не удалось создать эскиз для выдавливания ØD.");
        return false;
    }

    // 3) Рисуем окружность ØD (центр в (0,0))
    const double R = (double)D / 2.0;
    // Вариант 1: окружность по центру и радиусу (чаще всего так)
    doc2dBossD->ksCircle(0.0, 0.0, R, 1);

    // Завершаем эскиз
    if (!FinishSketch(skDefBossD))
    {
        AfxMessageBox(L"Не удалось завершить эскиз ØD.");
        return false;
    }

    // 4) Выдавливаем на l (по умолчанию обычно идёт по +Z, если у тебя BossExtrude так сделан)
    if (!BossExtrude(part, sketchBossD, l))
    {
        AfxMessageBox(L"Не удалось выдавить цилиндр ØD на l.");
        return false;
    }


    // -------------------- ПУНКТ 2: Ød вырезать на +3 по Z --------------------
    if (d <= 0)
    {
        AfxMessageBox(L"Некорректный d для пункта 2 (должен быть > 0).");
        return false;
    }

    ksEntityPtr sketchCut_d;
    ksSketchDefinitionPtr skDefCut_d;
    ksDocument2DPtr doc2dCut_d;

    if (!CreateSketchOnPlane(part, planeXOY, sketchCut_d, skDefCut_d, doc2dCut_d))
    {
        AfxMessageBox(L"Не удалось создать эскиз для выреза Ød.");
        return false;
    }

    // окружность Ød в центре
    doc2dCut_d->ksCircle(0.0, 0.0, (double)d / 2.0, 1);

    if (!FinishSketch(skDefCut_d))
    {
        AfxMessageBox(L"Не удалось завершить эскиз для выреза Ød.");
        return false;
    }

    const double cutDepth = 3.0;

        if (!CreateCutExtrudeBlind(part, sketchCut_d, cutDepth, po_z))
        {
            AfxMessageBox(L"Не удалось выполнить вырез Ød на 3 мм.");
            return false;
        }
        ksEntityPtr d_hole_plane;
        CreateOffsetPlaneXOY(part, cutDepth, d_hole_plane);
    
        ksEntityPtr sketch_d_hole;
        ksSketchDefinitionPtr skDef_d_hole;
        ksDocument2DPtr doc2d_d_hole;

        if (!CreateSketchOnPlane(part, d_hole_plane, sketch_d_hole, skDef_d_hole, doc2d_d_hole))
        {
            AfxMessageBox(L"Не удалось создать эскиз для выдавливания по резьбе.");
            return false;
        }
        doc2d_d_hole->ksCircle(0.0, 0.0, (double)int_thread / 2.0, 1);
        FinishSketch(skDef_d_hole);

        CreateCutExtrudeBlind(part, sketch_d_hole, cutDepth, po_z);
        //static bool CreateCutExtrudeThroughAll(ksPartPtr part, ksEntityPtr sketch, VARIANT_BOOL dir)
        
        if (!CreateCutExtrudeThroughAll(part, sketch_d_hole, po_z))
        {
            AfxMessageBox(L"Не удалось четатам.");
            return false;
        }

        double thDiam = 0.0, thPitch = 0.0;
        if (ParseThreadMetric(thread, thDiam, thPitch))
        {
            AddThreadAutoOnLastCylinder(part, l * 0.6, thDiam, thPitch, 0);
        }

        ksEntityCollectionPtr faces = part->EntityCollection(o3d_face);
        int cnt = faces->GetCount();
        ksEntityPtr lastFace = faces ? ksEntityPtr(faces->GetByIndex(cnt-2)) : nullptr;
        lastFace->Putname(L"gnezdo_gr");
        lastFace->Update();

        lastFace = faces ? ksEntityPtr(faces->GetByIndex(cnt-3)) : nullptr;
        lastFace->Putname(L"gnezdo_soo");
        lastFace->Update();

        lastFace = faces ? ksEntityPtr(faces->GetByIndex(7)) : nullptr;
        lastFace->Putname(L"gnezdo_gr_niz");
        lastFace->Update();

        ksSelectionMngPtr sel = doc3D->GetSelectionMng();
        sel->Select(lastFace);

        part->Update();
        doc3D->RebuildDocument();

        if (sborka == true) outDoc3D = doc3D;


    return true;
}
