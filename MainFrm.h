
// MainFrm.h: интерфейс класса CMainFrame
//

#pragma once
class Ckursovaya2Doc;
class CMainFrame : public CFrameWnd
{
	
protected: // создать только из сериализации
	CMainFrame() noexcept;
	DECLARE_DYNCREATE(CMainFrame)

// Атрибуты
public:

// Операции
public:

// Переопределение
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

// Реализация
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;


#endif
public:
	Ckursovaya2Doc* GetDocument();
protected:  // встроенные члены панели элементов управления
	CToolBar          m_wndToolBar;
	CStatusBar        m_wndStatusBar;

	CSplitterWnd m_wndSplitter;

// Созданные функции схемы сообщений
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnSbMenu();
	afx_msg void OnShaibaMenu();
	afx_msg void OnGnezdoMenu();
	afx_msg void OnGaikaMenu();
	afx_msg void OnOpenKompasTest();
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	afx_msg void OnContextMenu(CWnd* /*pWnd*/, CPoint /*point*/);
};


