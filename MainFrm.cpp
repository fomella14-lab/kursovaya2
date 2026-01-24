
// MainFrm.cpp: реализация класса CMainFrame
//

#include "pch.h"
#include "framework.h"

#include "CPicTree.h"
#include "CMyTree.h"
#include "MainFrm.h"
#include "kursovaya2Doc.h"
#include "resource.h"
#include"CSborkaDlg.h"
#include"CShaibaDlg.h"
#include"CGnezdoDlg.h"
#include"CGaikaDlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	ON_WM_CREATE()
	ON_COMMAND(ID_OPEN_KOMPAS_TEST, &CMainFrame::OnOpenKompasTest)
	ON_COMMAND(ID_SB_MENU, &CMainFrame::OnSbMenu)
	ON_COMMAND(ID_SHAIBA_MENU, &CMainFrame::OnShaibaMenu)
	ON_COMMAND(ID_GNEZDO_MENU, &CMainFrame::OnGnezdoMenu)
	ON_COMMAND(ID_GAIKA_MENU, &CMainFrame::OnGaikaMenu)
	ON_WM_CONTEXTMENU()
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // индикатор строки состояния
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};

// Создание или уничтожение CMainFrame

CMainFrame::CMainFrame() noexcept
{
	// TODO: добавьте код инициализации члена
}

CMainFrame::~CMainFrame()
{
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
	{
		TRACE0("Не удалось создать панель инструментов\n");
		return -1;      // не удалось создать
	}

	if (!m_wndStatusBar.Create(this))
	{
		TRACE0("Не удалось создать строку состояния\n");
		return -1;      // не удалось создать
	}
	m_wndStatusBar.SetIndicators(indicators, sizeof(indicators)/sizeof(UINT));

	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndToolBar);


	return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CFrameWnd::PreCreateWindow(cs) )
		return FALSE;
	// TODO: изменить класс Window или стили посредством изменения
	//  CREATESTRUCT cs

	return TRUE;
}

// Диагностика CMainFrame

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}


#endif //_DEBUG
Ckursovaya2Doc* CMainFrame::GetDocument()
{
	CView* pView = GetActiveView();
	if (!pView)
		return nullptr;

	CDocument* pBaseDoc = pView->GetDocument();
	if (!pBaseDoc)
		return nullptr;

	return DYNAMIC_DOWNCAST(Ckursovaya2Doc, pBaseDoc);
}

// Обработчики сообщений CMainFrame




void CMainFrame::OnOpenKompasTest()
{
	HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
	const bool needUninit = SUCCEEDED(hr);

	try
	{
		KompasObjectPtr kompas;
		hr = kompas.CreateInstance(CLSID_Application);
		if (FAILED(hr))
		{
			if (needUninit) CoUninitialize();
			return;
		}

		kompas->PutVisible(VARIANT_TRUE);   

	}
	catch (const _com_error& e)
	{
		CString msg;
		msg.Format(L"COM ошибка: %s\nHRESULT=0x%08X",
			e.ErrorMessage(), (unsigned)e.Error());
		AfxMessageBox(msg);
	}

	if (needUninit) CoUninitialize();
}


BOOL CMainFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	if (!m_wndSplitter.CreateStatic(this, 1, 2))
		return FALSE;

	if (!m_wndSplitter.CreateView(0, 0, RUNTIME_CLASS(CMyTree), CSize(300, 100), pContext))
		return FALSE;

	if (!m_wndSplitter.CreateView(0, 1, RUNTIME_CLASS(CPicTree), CSize(100, 100), pContext))
		return FALSE;


	return TRUE;
}

void CMainFrame::OnSbMenu()
{
	Ckursovaya2Doc* pDoc = GetDocument();
	if (!pDoc) return;
	CSborkaDlg dlg;
	if (dlg.DoModal() == IDOK) pDoc->UpdateAllViews(NULL);
}

void CMainFrame::OnShaibaMenu()
{
	Ckursovaya2Doc* pDoc = GetDocument();
	if (!pDoc) return;
	CShaibaDlg dlg;
	if (dlg.DoModal() == IDOK) pDoc->UpdateAllViews(NULL);
}

void CMainFrame::OnGnezdoMenu()
{
	Ckursovaya2Doc* pDoc = GetDocument();
	if (!pDoc) return;
	CGnezdoDlg dlg;
	if (dlg.DoModal() == IDOK) pDoc->UpdateAllViews(NULL);
}

void CMainFrame::OnGaikaMenu()
{
	Ckursovaya2Doc* pDoc = GetDocument();
	if (!pDoc) return;
	CGaikaDlg dlg;
	if (dlg.DoModal() == IDOK) pDoc->UpdateAllViews(NULL);
}


void CMainFrame::OnContextMenu(CWnd* /*pWnd*/, CPoint point)
{
	CMenu menu;
	if (!menu.LoadMenu(IDR_MENU2))
		return;

	CMenu* pPopup = menu.GetSubMenu(0);
	if (!pPopup)
		return;

	pPopup->TrackPopupMenu(
		TPM_LEFTALIGN | TPM_RIGHTBUTTON,
		point.x, point.y,
		this
	);
}
