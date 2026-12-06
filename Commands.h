#pragma once
#include <string>

class GameFacade; 

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute(GameFacade& facade) = 0;
};

class CreateUnitCommand : public ICommand {
    std::string type_; int x_, y_;
public:
    CreateUnitCommand(std::string t, int x, int y) : type_(t), x_(x), y_(y) {}
    void execute(GameFacade& f) override;
};

class MoveUnitCommand : public ICommand {
    int id_, x_, y_;
public:
    MoveUnitCommand(int id, int x, int y) : id_(id), x_(x), y_(y) {}
    void execute(GameFacade& f) override;
};

class AttackCommand : public ICommand {
    int id1_, id2_;
public:
    AttackCommand(int id1, int id2) : id1_(id1), id2_(id2) {}
    void execute(GameFacade& f) override;
};

class CollectCommand : public ICommand {
    int id_;
public:
    CollectCommand(int id) : id_(id) {}
    void execute(GameFacade& f) override;
};

class HealCommand : public ICommand {
    int id_;
public:
    HealCommand(int id) : id_(id) {}
    void execute(GameFacade& f) override;
};

class BuildCommand : public ICommand {
    std::string type_; int x_, y_;
public:
    BuildCommand(std::string t, int x, int y) : type_(t), x_(x), y_(y) {}
    void execute(GameFacade& f) override;
};

class ResearchCommand : public ICommand {
    std::string name_;
public:
    ResearchCommand(std::string n) : name_(n) {}
    void execute(GameFacade& f) override;
};

class DistributeCommand : public ICommand {
    int amount_, bId_;
public:
    DistributeCommand(int amount, int bId) : amount_(amount), bId_(bId) {}
    void execute(GameFacade& f) override;
};

class ProduceCommand : public ICommand {
    int bId_; std::string type_;
public:
    ProduceCommand(int bId, std::string t) : bId_(bId), type_(t) {}
    void execute(GameFacade& f) override;
};

class StatsCommand : public ICommand {
public:
    void execute(GameFacade& f) override;
};

class SetLoggerCommand : public ICommand {
    std::string type_, filename_;
public:
    SetLoggerCommand(std::string t, std::string f) : type_(t), filename_(f) {}
    void execute(GameFacade& f) override;
};

class SetFormatCommand : public ICommand {
    std::string format_;
public:
    SetFormatCommand(std::string fmt) : format_(fmt) {}
    void execute(GameFacade& f) override;
};