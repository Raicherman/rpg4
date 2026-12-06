#include "GameFacade.h"
#include "Handlers.h"
#include "Commands.h"
#include <iostream>

void CreateUnitCommand::execute(GameFacade& f) { std::cout << f.createUnit(type_, x_, y_) << "\n"; }
void MoveUnitCommand::execute(GameFacade& f) { std::cout << f.moveUnit(id_, x_, y_) << "\n"; }
void AttackCommand::execute(GameFacade& f) { std::cout << f.attack(id1_, id2_) << "\n"; }
void CollectCommand::execute(GameFacade& f) { std::cout << f.collect(id_) << "\n"; }
void HealCommand::execute(GameFacade& f) { std::cout << f.heal(id_) << "\n"; }
void BuildCommand::execute(GameFacade& f) { std::cout << f.build(type_, x_, y_) << "\n"; }
void ResearchCommand::execute(GameFacade& f) { std::cout << f.research(name_) << "\n"; }
void DistributeCommand::execute(GameFacade& f) { std::cout << f.distribute(amount_, bId_) << "\n"; }
void ProduceCommand::execute(GameFacade& f) { std::cout << f.produce(bId_, type_) << "\n"; }
void StatsCommand::execute(GameFacade& f) { std::cout << f.getStats() << "\n"; }

void SetLoggerCommand::execute(GameFacade& f) {
    try {
        f.getLogger()->setLoggerFromString(type_, filename_);
        std::cout << "Логгер изменен на: " << type_ << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }
}

void SetFormatCommand::execute(GameFacade& f) {
    f.getLogger()->setFormatterFromString(format_);
    std::cout << "Формат логов изменен на: " << format_ << "\n";
}

GameFacade::GameFacade(GameField& f, Base& b, TerrainMap& m)
    : mediator_(f, b, m), logger_(std::make_shared<LoggingProxy>()) {

    mediator_.setLogger(logger_);

    auto* create = new CreateHandler();
    auto* move = new MoveHandler();
    auto* attack = new AttackHandler();
    auto* collect = new CollectHandler();
    auto* heal = new HealHandler();
    auto* build = new BuildHandler();
    auto* research = new ResearchHandler();
    auto* produce = new ProduceHandler();
    auto* distribute = new DistributeHandler();
    auto* stats = new StatsHandler();
    auto* setLogger = new SetLoggerHandler();
    auto* setFormat = new SetFormatHandler();
    auto* help = new HelpHandler();

    create->setNext(move)->setNext(attack)->setNext(collect)
        ->setNext(heal)->setNext(build)->setNext(research)
        ->setNext(produce)->setNext(distribute)->setNext(stats)
        ->setNext(setLogger)->setNext(setFormat)->setNext(help);

    firstHandler_ = create;
}

GameFacade::~GameFacade() {
    Handler* curr = firstHandler_;
    while (curr) {
        Handler* next = curr->getNext();
        delete curr;
        curr = next;
    }
}

void GameFacade::processInput(const std::string& input) {
    if (input.empty()) return;
    logger_->log(LogEvent(LogLevel::INFO, "USER", input));
    if (!firstHandler_->handle(input, *this)) {
        std::cout << "Неизвестная команда. Введите 'help' для списка команд.\n";
    }
}