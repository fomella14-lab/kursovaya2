// CPicTree.cpp: файл реализации
//

#include "pch.h"
#include "CPicTree.h"
#include "kursovaya2Doc.h"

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
    CRect rc;
    GetClientRect(&rc);

    // очистка фона
    pDC->FillSolidRect(rc, ::GetSysColor(COLOR_WINDOW));

    if (m_img.IsNull())
        return;

    int imgW = m_img.GetWidth();
    int imgH = m_img.GetHeight();
    if (imgW <= 0 || imgH <= 0)
        return;

    // коэффициент масштабирования (чтобы ВЛЕЗЛА целиком)
    double scale = min(
        (double)rc.Width() / imgW,
        (double)rc.Height() / imgH
    );

    int w = (int)(imgW * scale);
    int h = (int)(imgH * scale);

    int x = (rc.Width() - w) / 2;
    int y = (rc.Height() - h) / 2;

    m_img.Draw(pDC->GetSafeHdc(), x, y, w, h);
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

void CPicTree::OnUpdate(CView* /*pSender*/, LPARAM /*lHint*/, CObject* /*pHint*/)
{
    Ckursovaya2Doc* pDoc = (Ckursovaya2Doc*)GetDocument();
    int id = pDoc->GetSelectedNodeId();

    if (!m_img.IsNull())
        m_img.Destroy();

    CString path;

    if (id == 0) path = L"res\\sborka.png";
    else if (id == 1) path = L"res\\gnezdo.png";
    else if (id == 2) path = L"res\\gaika1.png";
    else if (id == 3) path = L"res\\gaika2.png";
    else path = L"res\\shaiba.png";

    if (!path.IsEmpty())
        m_img.Load(path);

    Invalidate();
}
