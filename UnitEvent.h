#pragma once
#include <algorithm>
#include <cstddef>
#include <vector>

enum class UnitEventType { Created, Damaged, Destroyed };

struct UnitEvent {
    UnitEventType type;
    int unitId;
    int damage;         // >0 только для Damaged
    std::size_t tick;
};

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onUnitEvent(const UnitEvent& e) = 0;
};

class IObservable {
public:
    virtual ~IObservable() = default;

    void subscribe(IObserver* o) {
        if (o) observers_.push_back(o);
    }
    void unsubscribe(IObserver* o) {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), o),
            observers_.end());
    }
    void notify(const UnitEvent& e) {
        auto copy = observers_;                      
        for (auto* o : copy) {
            if (std::find(observers_.begin(), observers_.end(), o) != observers_.end())
                o->onUnitEvent(e);
        }
    }

private:
    std::vector<IObserver*> observers_;
};