// CPicTree.cpp: файл реализации
//

#include "pch.h"
#include "kursovaya2.h"
#include "CPicTree.h"


// CPicTree

IMPLEMENT_DYNCREATE(CPicTree, CView)

CPicTree::CPicTree()
{

}

CPicTree::~CPicTree()
{
}

BEGIN_MESSAGE_MAP(CPicTree, CView)
END_MESSAGE_MAP()


// Рисование CPicTree

void CPicTree::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: добавьте код отрисовки
}


// Диагностика CPicTree

#ifdef _DEBUG
void CPicTree::AssertValid() const
{
	CView::AssertValid();
}

#ifndef _WIN32_WCE
void CPicTree::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif
#endif //_DEBUG


// Обработчики сообщений CPicTree
