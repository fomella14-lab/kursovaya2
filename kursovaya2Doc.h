
// kursovaya2Doc.h: интерфейс класса Ckursovaya2Doc 
//


#pragma once


class Ckursovaya2Doc : public CDocument
{
protected: // создать только из сериализации
	Ckursovaya2Doc() noexcept;
	DECLARE_DYNCREATE(Ckursovaya2Doc)

// Атрибуты
public:

// Операции
public:
	void SetSelectedNodeId(int id) { m_selectedNodeId = id; UpdateAllViews(nullptr); }
	int  GetSelectedNodeId() const { return m_selectedNodeId; }
private:
	int m_selectedNodeId = 0;
// Переопределение
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS

// Реализация
public:
	virtual ~Ckursovaya2Doc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Созданные функции схемы сообщений
protected:
	DECLARE_MESSAGE_MAP()

#ifdef SHARED_HANDLERS
	// Вспомогательная функция, задающая содержимое поиска для обработчика поиска
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS
};
