#pragma once
#include <string>

class GameFacade; 

class Handler {
protected:
    Handler* next_ = nullptr;
public:
    virtual ~Handler() = default;
    Handler* setNext(Handler* next) { next_ = next; return next; }
    Handler* getNext() const { return next_; }

    
    virtual bool handle(const std::string& cmd, GameFacade& facade) = 0;
};

class CreateHandler : public Handler { public: bool handle(const std::string& cmd, GameFacade& facade) override; };
class MoveHandler : public Handler { public: bool handle(const std::string& cmd, GameFacade& facade) override; };
class AttackHandler : public Handler { public: bool handle(const std::string& cmd, GameFacade& facade) override; };
class CollectHandler : public Handler { public: bool handle(const std::string& cmd, GameFacade& facade) override; };
class HealHandler : public Handler { public: bool handle(const std::string& cmd, GameFacade& facade) override; };
class BuildHandler : public Handler { public: bool handle(const std::string& cmd, GameFacade& facade) override; };
class ResearchHandler : public Handler { public: bool handle(const std::string& cmd, GameFacade& facade) override; };
class DistributeHandler : public Handler { public: bool handle(const std::string& cmd, GameFacade& facade) override; };
class ProduceHandler : public Handler { public: bool handle(const std::string& cmd, GameFacade& facade) override; };
class StatsHandler : public Handler { public: bool handle(const std::string& cmd, GameFacade& facade) override; };
class HelpHandler : public Handler { public: bool handle(const std::string& cmd, GameFacade& facade) override; };
class SetLoggerHandler : public Handler { public: bool handle(const std::string& cmd, GameFacade& facade) override; };
class SetFormatHandler : public Handler { public: bool handle(const std::string& cmd, GameFacade& facade) override; };