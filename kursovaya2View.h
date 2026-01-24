
// kursovaya2View.h: интерфейс класса Ckursovaya2View
//

#pragma once


class Ckursovaya2View : public CView
{
protected: // создать только из сериализации
	Ckursovaya2View() noexcept;
	DECLARE_DYNCREATE(Ckursovaya2View)

// Атрибуты
public:
	Ckursovaya2Doc* GetDocument() const;

// Операции
public:

// Переопределение
public:
	virtual void OnDraw(CDC* pDC);  // переопределено для отрисовки этого представления
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Реализация
public:
	virtual ~Ckursovaya2View();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Созданные функции схемы сообщений
protected:
	DECLARE_MESSAGE_MAP()

};

#ifndef _DEBUG  // версия отладки в kursovaya2View.cpp
inline Ckursovaya2Doc* Ckursovaya2View::GetDocument() const
   { return reinterpret_cast<Ckursovaya2Doc*>(m_pDocument); }
#endif

