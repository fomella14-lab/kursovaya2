
// kursovaya2View.cpp: реализация класса Ckursovaya2View
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS можно определить в обработчиках фильтров просмотра реализации проекта ATL, эскизов
// и поиска; позволяет совместно использовать код документа в данным проекте.
#ifndef SHARED_HANDLERS
#include "kursovaya2.h"
#endif

#include "kursovaya2Doc.h"
#include "kursovaya2View.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// Ckursovaya2View

IMPLEMENT_DYNCREATE(Ckursovaya2View, CView)

BEGIN_MESSAGE_MAP(Ckursovaya2View, CView)
	// Стандартные команды печати
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
END_MESSAGE_MAP()

// Создание или уничтожение Ckursovaya2View

Ckursovaya2View::Ckursovaya2View() noexcept
{
	// TODO: добавьте код создания

}

Ckursovaya2View::~Ckursovaya2View()
{
}

BOOL Ckursovaya2View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: изменить класс Window или стили посредством изменения
	//  CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// Рисование Ckursovaya2View

void Ckursovaya2View::OnDraw(CDC* /*pDC*/)
{
	Ckursovaya2Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: добавьте здесь код отрисовки для собственных данных
}


// Печать Ckursovaya2View

BOOL Ckursovaya2View::OnPreparePrinting(CPrintInfo* pInfo)
{
	// подготовка по умолчанию
	return DoPreparePrinting(pInfo);
}

void Ckursovaya2View::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: добавьте дополнительную инициализацию перед печатью
}

void Ckursovaya2View::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: добавьте очистку после печати
}


// Диагностика Ckursovaya2View

#ifdef _DEBUG
void Ckursovaya2View::AssertValid() const
{
	CView::AssertValid();
}

void Ckursovaya2View::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

Ckursovaya2Doc* Ckursovaya2View::GetDocument() const // встроена неотлаженная версия
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(Ckursovaya2Doc)));
	return (Ckursovaya2Doc*)m_pDocument;
}
#endif //_DEBUG


// Обработчики сообщений Ckursovaya2View
