// CSborkaDlg.cpp: файл реализации
//

#include "pch.h"
#include "kursovaya2.h"
#include "afxdialogex.h"
#include "CSborkaDlg.h"
#include "CGnezdoDlg.h"
#include "CGaikaDlg.h"
#include "CShaibaDlg.h"
#include "CKompasSession.h"

extern CKompasSession g_KompasSession;

// Диалоговое окно CSborkaDlg

IMPLEMENT_DYNAMIC(CSborkaDlg, CDialogEx)

CSborkaDlg::CSborkaDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SB_DLG, pParent)
{

}

CSborkaDlg::~CSborkaDlg()
{
}

void CSborkaDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_SB_ISP, m_combo_size);
    DDX_Control(pDX, IDC_LIST_SB, m_list_param);
    DDX_Control(pDX, IDC_COMBO_GISP, m_combo_gisp);
}


BEGIN_MESSAGE_MAP(CSborkaDlg, CDialogEx)
	ON_CBN_SELCHANGE(IDC_COMBO_SB_ISP, &CSborkaDlg::OnCbnSelchangeComboSbIsp)
	ON_BN_CLICKED(IDC_BUTTON_BUILD, &CSborkaDlg::OnBnClickedBuild)
    ON_BN_CLICKED(IDOK, &CSborkaDlg::OnBnClickedOk)
    ON_CBN_SELCHANGE(IDC_COMBO_GISP, &CSborkaDlg::OnCbnSelchangeComboGisp)
END_MESSAGE_MAP()


// Обработчики сообщений CSborkaDlg





BOOL CSborkaDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_combo_size.ResetContent();

	m_combo_size.AddString(L"16");
	m_combo_size.AddString(L"27");
	m_combo_size.AddString(L"42");
	m_combo_size.AddString(L"52");

	CString s;
	s.Format(L"%d", tpsize);

	int index = m_combo_size.FindStringExact(-1, s);
	if (index >= 0)
		m_combo_size.SetCurSel(index);
	else
		m_combo_size.SetCurSel(0);

	FillParamsList();

    m_combo_gisp.AddString(L"1");
    m_combo_gisp.AddString(L"2");

	return TRUE; 

}

void CSborkaDlg::FillParamsList()
{

    int sel = m_combo_size.GetCurSel();
    if (sel < 0)
        return;

    CString text;
    m_combo_size.GetLBText(sel, text);
    tpsize = _wtoi(text);

    m_list_param.ResetContent();

    if (!ApplyTableCommon())
    {
        m_list_param.AddString(L"Нет данных для выбранного d");
        return;
    }

    CString line;

    line.Format(L"Типоразмер сальника: СПКФ%d", tpsize);
    m_list_param.AddString(line);

    line.Format(L"Наружные диаметры кабелей и проводов:%s", diam_param);
    m_list_param.AddString(line);


    line.Format(L"d = %d", d);
    m_list_param.AddString(line);

    line.Format(L"d1 = %d", d1);
    m_list_param.AddString(line);

    line.Format(L"d2 = %.1f", d2);
    m_list_param.AddString(line);

    line.Format(L"Обозначение резьбы: M%dx%.1f", rez1, rez2);
    m_list_param.AddString(line);

    line.Format(L"D = %.1f", D);
    m_list_param.AddString(line);

    line.Format(L"D1 = %d", D1);
    m_list_param.AddString(line);

    line.Format(L"L (max) = %d", L_max);
    m_list_param.AddString(line);

    line.Format(L"B = %d", B);
    m_list_param.AddString(line);

    line.Format(L"B1 = %d", B1);
    m_list_param.AddString(line);

    line.Format(L"Шайба: %dx%d ", shaiba1, shaiba2);
    m_list_param.AddString(line);
}

void CSborkaDlg::OnBnClickedOk()
{
    int sel = m_combo_size.GetCurSel();
    if (sel >= 0)
    {
        CString text;
        m_combo_size.GetLBText(sel, text);
        tpsize = _wtoi(text);
    }

    if (!ApplyTableCommon())
    {
        AfxMessageBox(L"Нет данных таблицы для выбранного d.");
        return;
    }

    CDialogEx::OnOK();
}

void CSborkaDlg::OnCbnSelchangeComboSbIsp()
{
    FillParamsList();
}


bool CSborkaDlg::ApplyTableCommon()
{

    switch (tpsize)
    {
    case 16: tpsize = 16; diam_param = L"От 4 до 8 включ."; d = 10; d1 = 8;  d2 = 4.5; rez1 = 16; rez2 = 1.0; D = 21.9; D1 = 34; L_max = 32; B = 37; B1 = 42; shaiba1 = 8;  shaiba2 = 14; break;
    case 27: tpsize = 27; diam_param = L"Св. 8 до 16 включ."; d = 20; d1 = 16; d2 = 5.5; rez1 = 27; rez2 = 1.5; D = 36.9; D1 = 46; L_max = 44; B = 50; B1 = 57; shaiba1 = 16; shaiba2 = 24; break;
    case 42: tpsize = 42; diam_param = L"Св. 16 до 28 включ."; d = 32; d1 = 28; d2 = 6.6; rez1 = 42; rez2 = 2.0; D = 53.0; D1 = 62; L_max = 60; B = 64; B1 = 73; shaiba1 = 28; shaiba2 = 38; break;
    case 52: tpsize = 52; diam_param = L"Св. 28 до 38 включ."; d = 40; d1 = 38; d2 = 6.6; rez1 = 52; rez2 = 2.0; D = 63.5; D1 = 76; L_max = 68; B = 79; B1 = 90; shaiba1 = 38; shaiba2 = 48; break;
    default:
        return false;
    }

    return true;
}



static CString MakeIndexedPath(const CString& folder, const CString& baseName, const CString& ext)
{


    for (int i = 1; i < 100000; ++i)
    {
        CString candidate;
        candidate.Format(L"%s\\%s_%03d.%s", folder.GetString(), baseName.GetString(), i, ext.GetString());

        if (!PathFileExistsW(candidate))
            return candidate;
    }

    return folder + L"\\" + baseName + L"." + ext;
}


CString CSborkaDlg::SaveSome(ksDocument3DPtr doc3D, const CString& name, const CString& format)
{
    if (!doc3D)
    {
        AfxMessageBox(L"SaveSome: doc3D == nullptr");
        return L"";
    }

    CString folder = L"C:\\Temp\\KompasParts";
    CString path;

    if (!PathFileExistsW(folder))
    {
        if (!CreateDirectoryW(folder, nullptr))
        {
            AfxMessageBox(L"SaveSome: не удалось создать папку C:\\Temp\\KompasParts");
            return L"";
        }
    }

    if (format == L"Detail") path = MakeIndexedPath(folder, name, L"m3d");
    else                     path = MakeIndexedPath(folder, name, L"a3d");

    if (doc3D->SaveAs(_bstr_t(path)) != VARIANT_TRUE)
    {
        AfxMessageBox(L"SaveAs вернул FALSE.");
        return L"";
    }
    return path;
}




bool InsertM3DToAssembly_SetPartFromFile(
    ksDocument3DPtr asmDoc,
    const CString& filePath,
    ksPartPtr asmTopPart,
    bool fixed,
    ksPartPtr& outCompPart)
{
    outCompPart = nullptr;

    if (!asmDoc || !asmTopPart)
    {
        return false;
    }

    if (!PathFileExistsW(filePath))
    {
        CString msg;
        msg.Format(L"Файл не найден:\n%s", filePath.GetString());
        AfxMessageBox(msg);
        return false;
    }


    ksPartCollectionPtr colBefore = asmDoc->PartCollection(VARIANT_TRUE);

    long beforeCount = colBefore->GetCount();

    VARIANT_BOOL ok = asmDoc->SetPartFromFile(
        _bstr_t(filePath),
        asmTopPart,
        fixed ? VARIANT_TRUE : VARIANT_FALSE);

    if (ok != VARIANT_TRUE)
    {
        CString msg;
        msg.Format(L"SetPartFromFile вернул FALSE:\n%s", filePath.GetString());
        AfxMessageBox(msg);
        return false;
    }

    asmDoc->RebuildDocument();

    ksPartCollectionPtr colAfter = asmDoc->PartCollection(VARIANT_TRUE);
    if (!colAfter)
    {
        AfxMessageBox(L"PartCollection(after) == nullptr");
        return false;
    }

    long afterCount = colAfter->GetCount();

    if (afterCount <= beforeCount)
    {
        AfxMessageBox(L"Компонент не добавился");
        return false;
    }

    IDispatchPtr disp = colAfter->GetByIndex(afterCount - 1);
    ksPartPtr compPart = disp;

    if (!compPart)
    {
        AfxMessageBox(L"Не удалось получить вставленный ksPart");
        return false;
    }

    _bstr_t fn = compPart->GetfileName();
    if (!fn || SysStringLen(fn) == 0)
    {
        AfxMessageBox(L"Вставленный part не содержит fileName");
        return false;
    }

    outCompPart = compPart;
    return true;
}

static ksEntityPtr FindFaceByName(ksPartPtr part, const wchar_t* name)
{
    if (!part) {
        AfxMessageBox(L"part == nullptr");
        return nullptr;
    }

    ksEntityCollectionPtr faces = part->EntityCollection((short)ksObj3dTypeEnum::o3d_face);
    if (!faces) {
        AfxMessageBox(L"faces == nullptr");
        return nullptr;
    }

    faces->refresh(); 

    const int cnt = (int)faces->GetCount();
    for (int i = 0; i < cnt; ++i)
    {
        IDispatchPtr disp = faces->GetByIndex(i);
        ksEntityPtr e = disp;
        if (!e) continue;

        _bstr_t nm = e->Getname(); 
        if ((BSTR)nm && _wcsicmp((LPCWSTR)nm, name) == 0)
            return e;
    }

    CString msg;
    msg.Format(L"Не найдено имя: %s", name);
    AfxMessageBox(msg);

    return nullptr;
}

bool Sovpadeniye(ksDocument3DPtr asmDoc, ksPartPtr partA, const wchar_t* faceNameA,ksPartPtr partB, const wchar_t* faceNameB, short direction, double val = 0.0)
{
    if (!asmDoc || !partA || !partB)
    {
        AfxMessageBox(L"MateCoincidenceByNames: nullptr doc/part");
        return false;
    }

    ksEntityPtr a = FindFaceByName(partA, faceNameA);
    ksEntityPtr b = FindFaceByName(partB, faceNameB);

    if (!a || !b)
    {
        CString msg;
        msg.Format(L"Coincidence: не найдены грани по именам:\nA=%s\nB=%s",
            faceNameA, faceNameB);
        AfxMessageBox(msg);
        return false;
    }



    VARIANT_BOOL ok = asmDoc->AddMateConstraint((long)MateConstraintType::mc_Coincidence, a, b, direction, VARIANT_TRUE, val);
    if (ok != VARIANT_TRUE)
    {
        AfxMessageBox(L"Coincidence: AddMateConstraint вернул FALSE");
        return false;
    }

    return true;
}

bool Soosnost(ksDocument3DPtr asmDoc,ksPartPtr partA, const wchar_t* cylNameA,ksPartPtr partB, const wchar_t* cylNameB, short direction = 0, short fixed = 1, double val = 0.0)
{
    if (!asmDoc || !partA || !partB)
    {
        AfxMessageBox(L"MateConcentricByNames: nullptr doc/part");
        return false;
    }

    ksEntityPtr a = FindFaceByName(partA, cylNameA);
    ksEntityPtr b = FindFaceByName(partB, cylNameB);

    if (!a || !b)
    {
        CString msg;
        msg.Format(L"Concentric: не найдены цилиндры/грани по именам:\nA=%s\nB=%s",
            cylNameA, cylNameB);
        AfxMessageBox(msg);
        return false;
    }

    
        VARIANT_BOOL ok = asmDoc->AddMateConstraint((long)MateConstraintType::mc_Concentric,
            a, b,
            direction, VARIANT_TRUE, val);

        if (ok != VARIANT_TRUE)
        {
            AfxMessageBox(L"Concentric: AddMateConstraint вернул FALSE");
            return false;
        }
    
    

    return true;
}

inline bool Rasstoyanie(ksDocument3DPtr asmDoc,
    ksPartPtr partA, const wchar_t* faceA,
    ksPartPtr partB, const wchar_t* faceB,
    double distance,
    short direction = 1,
    short fixed = 1)
{
    if (!asmDoc || !partA || !partB)
    {
        AfxMessageBox(L"MateDistanceByNames: nullptr doc/part");
        return false;
    }

    ksEntityPtr a = FindFaceByName(partA, faceA);
    ksEntityPtr b = FindFaceByName(partB, faceB);

    if (!a || !b)
    {
        CString msg;
        msg.Format(L"Distance: не найдены грани:\nA=%s\nB=%s", faceA, faceB);
        AfxMessageBox(msg);
        return false;
    }


    VARIANT_BOOL ok = asmDoc->AddMateConstraint(
        (long)mc_Distance,
        a,
        b,
        direction,
        fixed,
        distance  
    );

    if (ok != VARIANT_TRUE)
    {
        AfxMessageBox(L"AddMateConstraint(mc_Distance) вернул FALSE");
        return false;
    }

    return true;
}

void CSborkaDlg::OnBnClickedBuild()
{
    int sel = m_combo_size.GetCurSel();
    if (sel < 0)
    {
        AfxMessageBox(L"Выберите значение d.");
        return;
    }

    CString text;
    m_combo_size.GetLBText(sel, text);
    tpsize = _wtoi(text);

    if (!ApplyTableCommon())
    {
        AfxMessageBox(L"Нет данных таблицы для выбранного d.");
        return;
    }

    // 1) ГНЕЗДО
    ksDocument3DPtr doc3D_gn;
    CGnezdoDlg dlg_gnezdo;
    if (!dlg_gnezdo.GnezdoForSborka(tpsize, doc3D_gn))
        return;

    CString gnezdoPath = SaveSome(doc3D_gn, L"Gnezdo", L"Detail");
    if (gnezdoPath.IsEmpty()) return;
 

    // 2) ШАЙБЫ
    ksDocument3DPtr doc3D_sh1, doc3D_sh2;
    CShaibaDlg dlg_sh;
    if (!dlg_sh.ShaibaForSborka(shaiba2, doc3D_sh1, doc3D_sh2))
        return;

    CString sh1Path = SaveSome(doc3D_sh1, L"Shaiba1", L"Detail");
    CString sh2Path = SaveSome(doc3D_sh2, L"Shaiba2", L"Detail");
    if (sh1Path.IsEmpty() || sh2Path.IsEmpty()) return;

    // 3) ГАЙКА
    ksDocument3DPtr doc3D_ga;
    CGaikaDlg dlg_ga;
    if (!dlg_ga.GailkaForSborka(tpsize, doc3D_ga, isp))
        return;

    CString gaPath = SaveSome(doc3D_ga, L"Gaika", L"Detail");
    if (gaPath.IsEmpty()) return;

    ksDocument3DPtr asmDoc;
    ksPartPtr asmTop;
    if (!g_KompasSession.CreateNewAssembly(asmDoc, asmTop))
    {
        AfxMessageBox(L"Не удалось создать документ сборки.");
        return;
    }

    // 4) вставляем детали в сборку
    ksPartPtr gnezdoPart, sh1Part, sh2Part, gaPart;

    if (!InsertM3DToAssembly_SetPartFromFile(asmDoc, gnezdoPath, asmTop, true, gnezdoPart)) return;
    if (!InsertM3DToAssembly_SetPartFromFile(asmDoc, sh1Path, asmTop, false, sh1Part))   return;
    if (!InsertM3DToAssembly_SetPartFromFile(asmDoc, sh2Path, asmTop, false, sh2Part))   return;
    if (!InsertM3DToAssembly_SetPartFromFile(asmDoc, gaPath, asmTop, false, gaPart))    return;

    Soosnost(asmDoc, gnezdoPart, L"gnezdo_soo", sh1Part, L"sh_soo", (short)0);
    Sovpadeniye(asmDoc, gnezdoPart, L"gnezdo_gr", sh1Part, L"sh_gr_niz", (short)0);
    Sovpadeniye(asmDoc, sh1Part, L"sh_gr_verh", sh2Part, L"sh_gr_niz", (short)0);
    Soosnost(asmDoc, sh2Part, L"sh_soo", sh1Part, L"sh_soo", (short)0);
    Soosnost(asmDoc, gnezdoPart, L"gnezdo_soo", gaPart, L"gaika_soo", (short)0);
    Rasstoyanie(asmDoc,  gnezdoPart, L"gnezdo_gr_niz", gaPart, L"gaika_gr", -L_max, -1, (short)0);

    asmDoc->RebuildDocument();

    //5) сохраняем сборку
    CString asmPath = SaveSome(asmDoc, L"Sborka", L"Sborka");
    if (asmPath.IsEmpty()) return;


}

void CSborkaDlg::OnCbnSelchangeComboGisp()
{
    int sel = m_combo_gisp.GetCurSel();
    if (sel < 0)
        return;

    CString text;
    m_combo_gisp.GetLBText(sel, text);
    isp = _wtoi(text);
}

