#pragma once
#include "GameMediator.h"
#include "LoggingProxy.h"
#include <string>

class Handler;

class GameFacade {
public:
    GameFacade(GameField& f, Base& b, TerrainMap& m);
    ~GameFacade();

    void processInput(const std::string& input);
    std::shared_ptr<LoggingProxy> getLogger() { return logger_; }

    std::string createUnit(const std::string& t, int x, int y) { return mediator_.createUnit(t, x, y); }
    std::string moveUnit(int id, int x, int y) { return mediator_.moveUnit(id, x, y); }
    std::string attack(int id1, int id2) { return mediator_.attack(id1, id2); }
    std::string collect(int id) { return mediator_.collect(id); }
    std::string heal(int id) { return mediator_.heal(id); }
    std::string build(const std::string& t, int x, int y) { return mediator_.build(t, x, y); }
    std::string research(const std::string& n) { return mediator_.research(n); }
    std::string distribute(int a, int b) { return mediator_.distribute(a, b); }
    std::string produce(int b, const std::string& t) { return mediator_.produce(b, t); }
    std::string getStats() { return mediator_.getStats(); }

private:
    GameMediator mediator_;
    Handler* firstHandler_;
    std::shared_ptr<LoggingProxy> logger_;
};