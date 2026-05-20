#pragma once

// ======================================================
// Паттерн: Наблюдатель (Observer) — поведенческий
// Модели подписываются на репозиторий и обновляются
// автоматически при изменении данных
// ======================================================

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onDataChanged() = 0;
};

class ISubject {
public:
    virtual ~ISubject() = default;
    virtual void addObserver(IObserver *obs) = 0;
    virtual void removeObserver(IObserver *obs) = 0;
    virtual void notifyObservers() = 0;
};
