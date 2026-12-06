#include "Handlers.h"
#include "GameFacade.h"
#include "Commands.h"
#include <sstream>
#include <iostream>

static bool parsePos(const std::string& posStr, int& x, int& y) {
    std::istringstream ps(posStr);
    char comma;
    if (ps >> x >> comma >> y && comma == ',') return true;
    return false;
}

bool CreateHandler::handle(const std::string& cmd, GameFacade& facade) {
    std::istringstream iss(cmd);
    std::string c1, c2, type, at, pos;
    iss >> c1;
    if (c1 == "create") {
        iss >> c2 >> type >> at >> pos;
        if (c2 != "unit" || at != "at") { std::cout << "Ошибка: неверный синтаксис. Ожидалось: create unit <type> at <x>,<y>\n"; return true; }
        int x, y;
        if (!parsePos(pos, x, y)) { std::cout << "Ошибка: неверные координаты.\n"; return true; }
        CreateUnitCommand(type, x, y).execute(facade);
        return true;
    }
    return next_ ? next_->handle(cmd, facade) : false;
}

bool MoveHandler::handle(const std::string& cmd, GameFacade& facade) {
    std::istringstream iss(cmd);
    std::string c1, c2, c3, to, pos; int id;
    iss >> c1;
    if (c1 == "move") {
        iss >> c2 >> id >> c3 >> pos;
        if (c2 != "unit" || c3 != "to") { std::cout << "Ошибка: неверный синтаксис. Ожидалось: move unit <id> to <x>,<y>\n"; return true; }
        int x, y;
        if (!parsePos(pos, x, y)) { std::cout << "Ошибка: неверные координаты.\n"; return true; }
        MoveUnitCommand(id, x, y).execute(facade);
        return true;
    }
    return next_ ? next_->handle(cmd, facade) : false;
}

bool AttackHandler::handle(const std::string& cmd, GameFacade& facade) {
    std::istringstream iss(cmd);
    std::string c1, c2, id1, target, id2;
    iss >> c1;
    if (c1 == "attack") {
        iss >> c2 >> id1 >> target >> id2;
        if (c2 != "unit" || target != "target") { std::cout << "Ошибка: неверный синтаксис. Ожидалось: attack unit <id> target <id>\n"; return true; }
        AttackCommand(std::stoi(id1), std::stoi(id2)).execute(facade);
        return true;
    }
    return next_ ? next_->handle(cmd, facade) : false;
}

bool CollectHandler::handle(const std::string& cmd, GameFacade& facade) {
    std::istringstream iss(cmd);
    std::string c1, c2, from; int id;
    iss >> c1;
    if (c1 == "collect") {
        iss >> c2 >> id >> from;
        if (c2 != "unit") { std::cout << "Ошибка: неверный синтаксис. Ожидалось: collect unit <id>\n"; return true; }
        CollectCommand(id).execute(facade);
        return true;
    }
    return next_ ? next_->handle(cmd, facade) : false;
}

bool HealHandler::handle(const std::string& cmd, GameFacade& facade) {
    std::istringstream iss(cmd);
    std::string c1, c2; int id;
    iss >> c1;
    if (c1 == "heal") {
        iss >> c2 >> id;
        if (c2 != "unit") { std::cout << "Ошибка: неверный синтаксис. Ожидалось: heal unit <id>\n"; return true; }
        HealCommand(id).execute(facade);
        return true;
    }
    return next_ ? next_->handle(cmd, facade) : false;
}

bool BuildHandler::handle(const std::string& cmd, GameFacade& facade) {
    std::istringstream iss(cmd);
    std::string c1, type, at, pos;
    iss >> c1;
    if (c1 == "build") {
        iss >> type >> at >> pos;
        if (at != "at") { std::cout << "Ошибка: неверный синтаксис. Ожидалось: build <type> at <x>,<y>\n"; return true; }
        int x, y;
        if (!parsePos(pos, x, y)) { std::cout << "Ошибка: неверные координаты.\n"; return true; }
        BuildCommand(type, x, y).execute(facade);
        return true;
    }
    return next_ ? next_->handle(cmd, facade) : false;
}

bool ResearchHandler::handle(const std::string& cmd, GameFacade& facade) {
    std::istringstream iss(cmd);
    std::string c1, name;
    iss >> c1;
    if (c1 == "research") {
        iss >> name;
        ResearchCommand(name).execute(facade);
        return true;
    }
    return next_ ? next_->handle(cmd, facade) : false;
}

bool DistributeHandler::handle(const std::string& cmd, GameFacade& facade) {
    std::istringstream iss(cmd);
    std::string c1, to; int amount, bId;
    iss >> c1;
    if (c1 == "distribute") {
        iss >> amount >> to >> bId;
        if (to != "to") { std::cout << "Ошибка: неверный синтаксис. Ожидалось: distribute <amount> to <buildingId>\n"; return true; }
        DistributeCommand(amount, bId).execute(facade);
        return true;
    }
    return next_ ? next_->handle(cmd, facade) : false;
}

bool ProduceHandler::handle(const std::string& cmd, GameFacade& facade) {
    std::istringstream iss(cmd);
    std::string c1, type, in; int bId;
    iss >> c1;
    if (c1 == "produce") {
        iss >> type >> in >> bId;
        if (in != "in") { std::cout << "Ошибка: неверный синтаксис. Ожидалось: produce <type> in <buildingId>\n"; return true; }
        ProduceCommand(bId, type).execute(facade);
        return true;
    }
    return next_ ? next_->handle(cmd, facade) : false;
}

bool StatsHandler::handle(const std::string& cmd, GameFacade& facade) {
    if (cmd == "stats") {
        StatsCommand().execute(facade);
        return true;
    }
    return next_ ? next_->handle(cmd, facade) : false;
}

bool SetLoggerHandler::handle(const std::string& cmd, GameFacade& facade) {
    std::istringstream iss(cmd);
    std::string c1, type, filename;
    iss >> c1;
    if (c1 == "set_logger") {
        iss >> type;
        if (type == "file") iss >> filename;
        SetLoggerCommand(type, filename).execute(facade);
        return true;
    }
    return next_ ? next_->handle(cmd, facade) : false;
}

bool SetFormatHandler::handle(const std::string& cmd, GameFacade& facade) {
    std::istringstream iss(cmd);
    std::string c1, format;
    iss >> c1;
    if (c1 == "set_format") {
        iss >> format;
        SetFormatCommand(format).execute(facade);
        return true;
    }
    return next_ ? next_->handle(cmd, facade) : false;
}


bool HelpHandler::handle(const std::string& cmd, GameFacade& facade) {
    if (cmd == "help") {
        std::cout << "Доступные команды:\n"
            << "create unit <type> at <x>,<y>\n"
            << "move unit <id> to <x>,<y>\n"
            << "attack unit <id> target <id>\n"
            << "collect unit <id>\n"
            << "heal unit <id>\n"
            << "build <type> at <x>,<y>\n"
            << "research <name>\n"
            << "distribute <amount> to <buildingId>\n"
            << "produce <unitType> in <buildingId>\n"
            << "stats\n"
            << "set_logger <console|file|file null> [filename]\n"
            << "set_format <text|json|csv>\n"
            << "exit\n";
        return true;
    }
    return next_ ? next_->handle(cmd, facade) : false;
}