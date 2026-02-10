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

bool SaveDetail(const CString& savePath, ksDocument3DPtr doc)
{
    if (doc->SaveAs(savePath.GetString()) != VARIANT_TRUE) return false;

    return true;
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

    // 2) Окружность диаметром D
    ksEntityPtr sketchOuter;
    ksSketchDefinitionPtr skDefOuter;
    ksDocument2DPtr doc2dOuter;

    CreateSketchOnPlane(part, planeXOY, sketchOuter, skDefOuter, doc2dOuter);

    DrawCircle2D(doc2dOuter, D);

    FinishSketch(skDefOuter);

    // 3) Выдавить на s
    BossExtrude(part, sketchOuter, s);
    
    // 4) Отверстие d через всё 
    ksEntityPtr sketchHole;
    ksSketchDefinitionPtr skDefHole;
    ksDocument2DPtr doc2dHole;

    CreateSketchOnPlane(part, planeXOY, sketchHole, skDefHole, doc2dHole);

    DrawCircle2D(doc2dHole, (double)d);

    FinishSketch(skDefHole);

    CutExtrude(part, sketchHole, s + 1.0);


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


        //фаска снизу
        ksEntityPtr chamferEntity = part->NewEntity(o3d_chamfer);
        ksChamferDefinitionPtr chamferDef = chamferEntity->GetDefinition();
        ksEntityCollectionPtr chamferEdges(chamferDef->array());

        ksEntityCollectionPtr faces = part->EntityCollection(o3d_face);
        faces->refresh();
        int cnt = faces->GetCount();
        ksEntityPtr face = faces->GetByIndex(cnt - 2);
        if (!face) return false;

        ksFaceDefinitionPtr faceDef = face->GetDefinition();
        if (!faceDef) return false;

        ksEdgeCollectionPtr faceEdges = faceDef->EdgeCollection();
        faceEdges->refresh();
        IDispatchPtr dispEdge = faceEdges->Last();
        chamferEdges->Add(dispEdge);
        chamferDef->SetChamferParam(VARIANT_FALSE, 0.5, 0.5);

        chamferEntity->Create();

        
        ksEntityPtr lastFace = faces ? ksEntityPtr(faces->GetByIndex(7)) : nullptr;
        lastFace->Putname(L"gaika_gr");
        lastFace->Update();

        lastFace = faces ? ksEntityPtr(faces->GetByIndex(cnt - 2)) : nullptr;
        lastFace->Putname(L"gaika_soo");
        lastFace->Update();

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

        const double area = fdef->GetArea(0);
        if (area > bestArea)
        {
            bestArea = area;
            bestFace = faceEnt; 
        }
    }

    return bestFace;
}

static bool DrawHex_Cyclic_3a3b_VerticalSides(ksDocument2DPtr doc2d, double D2, double B1)
{
    const double PI = 3.14159265358979323846;
    double R = D2 / 2.0;

    if (R <= 0.0) return false;
    if (B1 <= 0.0 ||  B1 >= 2.0 * R) return false; 

    // Центральный угол theta между вершинами 0 и 3: B1 = 2R sin(theta/2)
    double theta = 2.0 * asin(B1 / (2.0 * R)); // рад
    double thetaDeg = theta * 180.0 / PI;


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


static void Draw3HolesOnBoltCircle180(ksDocument2DPtr doc2d, double D1, double holeDiam)
{
    const double PI = 3.14159265358979323846;
    double R = D1 / 2.0;

    doc2d->ksCircle(-R, 0.0, holeDiam / 2.0, 1);

    double ang = 120.0 * PI / 180.0;
    double x = R * cos(ang);
    double y = R * sin(ang);
    doc2d->ksCircle(-x, -y, holeDiam / 2.0, 1);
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

    if (!def->SetSideParam(dir, etThroughAll, 0.0, 0.0, VARIANT_FALSE)) return false;

    return cut->Create() == VARIANT_TRUE;
}

static bool CutExtrudeThroughAll(ksPartPtr part, ksEntityPtr sketch, VARIANT_BOOL dir)
{
    return CreateCutExtrudeThroughAll(part, sketch, dir);
}

static bool CreateCutExtrudeBlind(ksPartPtr part, ksEntityPtr sketch, double depth, VARIANT_BOOL side1)
{


    ksEntityPtr cut = part->NewEntity(o3d_cutExtrusion);
    if (!cut) return false;

    ksCutExtrusionDefinitionPtr def = cut->GetDefinition();
    if (!def) return false;

    if (!def->SetSketch(sketch)) return false;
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
    g_KompasSession.CreateNewPart(doc3D, part);

    ksEntityPtr planeXOY = part->GetDefaultEntity(o3d_planeXOY);


    ksEntityPtr sketchBase;
    ksSketchDefinitionPtr skDefBase;
    ksDocument2DPtr doc2dBase;

    CreateSketchOnPlane(part, planeXOY, sketchBase, skDefBase, doc2dBase);

    // неправильный шестиугольник, вершины на диаметр D2, две стороны вертикальные
    DrawHex_Cyclic_3a3b_VerticalSides(doc2dBase, (double)D2, (double)B1);
    FinishSketch(skDefBase);
    const double h = 3.0;
    BossExtrude(part, sketchBase, h);
    ksEntityPtr planeTop;
    CreateOffsetPlaneXOY(part, h, planeTop, VARIANT_FALSE);
    ksEntityPtr topFace = planeXOY;


    ksEntityPtr sketchHoles;
    ksSketchDefinitionPtr skDefHoles;
    ksDocument2DPtr doc2dHoles;

    CreateSketchOnPlane(part, planeXOY, sketchHoles, skDefHoles, doc2dHoles);
    Draw3HolesOnBoltCircle180(doc2dHoles, (double)D1, (double)d1);

    FinishSketch(skDefHoles);
    CutExtrudeThroughAll(part, sketchHoles, VARIANT_FALSE);

    ksEntityPtr sketchCsk;
    ksSketchDefinitionPtr skDefCsk;
    ksDocument2DPtr doc2dCsk;

    CreateSketchOnPlane(part, planeXOY, sketchCsk, skDefCsk, doc2dCsk);

    Draw3HolesOnBoltCircle180(doc2dCsk, (double)D1, (double)d2);

    FinishSketch(skDefCsk);
    const double cskDepth = 1.5; 
    CreateCutExtrudeBlind(part, sketchCsk, cskDepth, VARIANT_FALSE);

    ksEntityPtr sketchBossD;
    ksSketchDefinitionPtr skDefBossD;
    ksDocument2DPtr doc2dBossD;

    CreateSketchOnPlane(part, planeXOY, sketchBossD, skDefBossD, doc2dBossD);
    const double R = (double)D / 2.0;
    doc2dBossD->ksCircle(0.0, 0.0, R, 1);
    !FinishSketch(skDefBossD);

    BossExtrude(part, sketchBossD, l);



    ksEntityPtr sketchCut_d;
    ksSketchDefinitionPtr skDefCut_d;
    ksDocument2DPtr doc2dCut_d;

    CreateSketchOnPlane(part, planeXOY, sketchCut_d, skDefCut_d, doc2dCut_d);

    // окружность диаметром d в центре
    doc2dCut_d->ksCircle(0.0, 0.0, (double)d / 2.0, 1);

    FinishSketch(skDefCut_d);

    const double cutDepth = 3.0;

    CreateCutExtrudeBlind(part, sketchCut_d, cutDepth, po_z);
    ksEntityPtr d_hole_plane;
    CreateOffsetPlaneXOY(part, cutDepth, d_hole_plane);
    
    ksEntityPtr sketch_d_hole;
    ksSketchDefinitionPtr skDef_d_hole;
    ksDocument2DPtr doc2d_d_hole;

    CreateSketchOnPlane(part, d_hole_plane, sketch_d_hole, skDef_d_hole, doc2d_d_hole);
    doc2d_d_hole->ksCircle(0.0, 0.0, (double)int_thread / 2.0, 1);
    FinishSketch(skDef_d_hole);

    CreateCutExtrudeBlind(part, sketch_d_hole, cutDepth, po_z);
        
    CreateCutExtrudeThroughAll(part, sketch_d_hole, po_z);
    double thDiam = 0.0, thPitch = 0.0;
    ParseThreadMetric(thread, thDiam, thPitch);






//грань для фаски снизу
    ksEntityPtr chamferEntity = part->NewEntity(o3d_chamfer);
    ksChamferDefinitionPtr chamferDef = chamferEntity->GetDefinition();
    

    ksEntityCollectionPtr chamferEdges(chamferDef->array());


    ksEntityCollectionPtr faces = part->EntityCollection(o3d_face);
    faces->refresh();

    ksEntityPtr face = faces->GetByIndex(7);
    if (!face) return false;

    ksFaceDefinitionPtr faceDef = face->GetDefinition();
    if (!faceDef) return false;

    //IDispatchPtr dispEdges = faceDef->EdgeCollection(); 
    //if (!dispEdges) return false;

    ksEdgeCollectionPtr faceEdges = faceDef->EdgeCollection();

    faceEdges->refresh();
    int n = faceEdges->GetCount();

    ksSelectionMngPtr sel = doc3D->GetSelectionMng();

    IDispatchPtr dispEdge = faceEdges->GetByIndex(n - 4);
    chamferEdges->Add(dispEdge);
    chamferDef->SetChamferParam(VARIANT_FALSE, 0.5, 0.5);
    

    //фаска сверху

    int cnt = faces->GetCount();

    face = faces->GetByIndex(cnt - 1);
    faceDef = face->GetDefinition();
    faceEdges = faceDef->EdgeCollection();

    dispEdge = faceEdges->First();
    chamferEdges->Add(dispEdge);
    //sel->Select(dispEdge);

    chamferEntity->Create();
    
    

    ksEntityPtr lastFace = faces ? ksEntityPtr(faces->GetByIndex(cnt-2)) : nullptr;
    lastFace->Putname(L"gnezdo_gr");
    lastFace->Update();

    lastFace = faces ? ksEntityPtr(faces->GetByIndex(cnt-3)) : nullptr;
    lastFace->Putname(L"gnezdo_soo");
    lastFace->Update();

    lastFace = faces ? ksEntityPtr(faces->GetByIndex(7)) : nullptr;
    lastFace->Putname(L"gnezdo_gr_niz");
    lastFace->Update();

    part->Update();
    doc3D->RebuildDocument();

    if (sborka == true) outDoc3D = doc3D;

    return true;
}
