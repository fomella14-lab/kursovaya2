// CSborkaDlg.cpp: файл реализации
//

#include "pch.h"
#include "kursovaya2.h"
#include "afxdialogex.h"
#include "CSborkaDlg.h"
#include "CGnezdoDlg.h"
#include "CGaikaDlg.h"
#include "CShaibaDlg.h"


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

	// 4. Заполняем список параметров
	FillParamsList();

    m_combo_gisp.AddString(L"1");
    m_combo_gisp.AddString(L"2");

	return TRUE;  // return TRUE unless you set the focus to a control
	// Исключение: страница свойств OCX должна возвращать значение FALSE
}

void CSborkaDlg::FillParamsList()
{
    // Считать выбранный d из ComboBox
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
    // folder: "C:\\Temp\\KompasParts"
    // baseName: "Gnezdo"
    // ext: "m3d" (без точки)

    for (int i = 1; i < 100000; ++i)
    {
        CString candidate;
        candidate.Format(L"%s\\%s_%03d.%s", folder.GetString(), baseName.GetString(), i, ext.GetString());

        if (!PathFileExistsW(candidate))
            return candidate;
    }

    // на практике не дойдёт, но пусть будет
    return folder + L"\\" + baseName + L"." + ext;
}

void CSborkaDlg::SaveSome(ksDocument3DPtr doc3D, CString name, CString format)
{
    CString folder = L"C:\\Temp\\KompasParts";
    CString savePath;

    if (format == L"Detail") savePath = MakeIndexedPath(folder, name, L"m3d");
    else                     savePath = MakeIndexedPath(folder, name, L"a3d");

    VARIANT_BOOL saved = doc3D->SaveAs(_bstr_t(savePath));
    if (saved != VARIANT_TRUE)
    {
        AfxMessageBox(L"SaveAs вернул FALSE.");
        return;
    }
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


    ksDocument3DPtr doc3D_gn;     
    CGnezdoDlg dlg_gnezdo;
    dlg_gnezdo.GnezdoForSborka(tpsize, doc3D_gn);
    SaveSome(doc3D_gn, (L"Gnezdo"), (L"Detail"));

    ksDocument3DPtr doc3D_sh1, doc3D_sh2;
    CShaibaDlg dlg_sh;
    dlg_sh.ShaibaForSborka(shaiba2, doc3D_sh1, doc3D_sh2);
    SaveSome(doc3D_sh1, (L"Shaiba1"), (L"Detail"));
    SaveSome(doc3D_sh2, (L"Shaiba2"), (L"Detail"));


    ksDocument3DPtr doc3D_ga;
    CGaikaDlg dlg_ga;
    dlg_ga.GailkaForSborka(tpsize, doc3D_ga, isp);
    SaveSome(doc3D_ga, (L"Gaika"), (L"Detail"));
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

//bool InsertPartToAssembly(ksDocument3DPtr asmDoc, const CString& partPath, ksEntityPtr& outCompEnt)
//{
//    if (!asmDoc) return false;
//
//    // 1) Получаем Part сборки
//    ksPartPtr asmPart = asmDoc->GetPart(o3d_part);
//    if (!asmPart) return false;
//
//    // 2) Создаём сущность "Компонент"
//    ksEntityPtr compEnt = asmPart->NewEntity(o3d_component);
//    if (!compEnt) return false;
//
//    // 3) Получаем definition компонента
//    ksComponentDefinitionPtr compDef = compEnt->GetDefinition();
//    if (!compDef) return false;
//
//    // 4) Указываем путь к файлу детали/подсборки
//    // В некоторых версиях это SetFileName / PutFileName / fileName = ...
//    compDef->SetFileName(_bstr_t(partPath));
//
//    // 5) Создаём компонент в сборке
//    if (compEnt->Create() != VARIANT_TRUE)
//        return false;
//
//    outCompEnt = compEnt;
//    return true;
//}
