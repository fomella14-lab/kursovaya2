#include "pch.h"
#include "KompasBuilder.h"
#include <cmath>
#include "DrawKompas.cpp"
#include "CKompasSession.h"

extern CKompasSession g_KompasSession;

bool BuildShaibaInKompas(int d, int D, double s)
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

    return true;
}

bool BuildGaikaInKompas(int exec, int m, int d, const CString& thread,
    double D, double s, int l)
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

        return true;
    }

    AfxMessageBox(L"Неизвестное значение exec.");
    return false;
}
