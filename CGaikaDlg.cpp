// CGaikaDlg.cpp: файл реализации
//

#include "pch.h"
#include "kursovaya2.h"
#include "afxdialogex.h"
#include "CGaikaDlg.h"


// Диалоговое окно CGaikaDlg

IMPLEMENT_DYNAMIC(CGaikaDlg, CDialogEx)

CGaikaDlg::CGaikaDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_GAIKA_DLG, pParent)
	, m_isp(0)
    , m_d(10)
{

}

CGaikaDlg::~CGaikaDlg()
{
}

void CGaikaDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RADIO1, m_isp);
	DDX_Control(pDX, IDC_COMBO1, m_combo_d);
	DDX_Control(pDX, IDC_LIST1, m_listParams);
}


BEGIN_MESSAGE_MAP(CGaikaDlg, CDialogEx)
    ON_BN_CLICKED(IDOK, &CGaikaDlg::OnBnClickedOk)
    ON_CBN_SELCHANGE(IDC_COMBO1, &CGaikaDlg::OnCbnSelchangeCombo1)
END_MESSAGE_MAP()


// Обработчики сообщений CGaikaDlg

BOOL CGaikaDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // 1. Заполняем ComboBox значениями d
    m_combo_d.ResetContent();

    m_combo_d.AddString(L"10");
    m_combo_d.AddString(L"14");
    m_combo_d.AddString(L"20");
    m_combo_d.AddString(L"25");
    m_combo_d.AddString(L"32");
    m_combo_d.AddString(L"40");
    m_combo_d.AddString(L"45");
    m_combo_d.AddString(L"60");
    m_combo_d.AddString(L"80");

    // 2. Применяем значение radio-кнопок (m_isp)
    UpdateData(FALSE);

    // 3. Выбираем в ComboBox значение m_d
    CString s;
    s.Format(L"%d", m_d);

    int index = m_combo_d.FindStringExact(-1, s);
    if (index >= 0)
        m_combo_d.SetCurSel(index);
    else
        m_combo_d.SetCurSel(0);

    // 4. Заполняем список параметров
    FillParamsList();

    return TRUE;
}

void CGaikaDlg::FillParamsList()
{
    // 1) Узнать выбранный d из ComboBox
    int sel = m_combo_d.GetCurSel();
    if (sel < 0)
        return;

    CString text;
    m_combo_d.GetLBText(sel, text);

    int d = _wtoi(text); // перевести "20" -> 20

    // 2) Очистить ListBox и заполнить параметрами
    m_listParams.ResetContent();

    // Здесь мы пока выводим “примерные строки”.
    // Позже мы подставим точные значения из таблицы для исп.1 и исп.2
    CString line;

    line.Format(L"d = %d", d);
    m_listParams.AddString(line);

    if (m_isp == 0)
        m_listParams.AddString(L"Исполнение: 1");
    else
        m_listParams.AddString(L"Исполнение: 2");

    // Пример дополнительных параметров (позже заменим на реальные из таблиц)
    m_listParams.AddString(L"D = ...");
    m_listParams.AddString(L"s = ...");
    m_listParams.AddString(L"l = ...");
}

void CGaikaDlg::OnBnClickedOk()
{
    // обновить m_isp (radio) из диалога
    UpdateData(TRUE);

    // считать d из ComboBox
    int sel = m_combo_d.GetCurSel();
    if (sel >= 0)
    {
        CString text;
        m_combo_d.GetLBText(sel, text);
        m_d = _wtoi(text);
    }

    CDialogEx::OnOK();
}


void CGaikaDlg::OnCbnSelchangeCombo1()
{
    FillParamsList();
}
