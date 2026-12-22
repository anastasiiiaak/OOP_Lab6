//
//  ShopSystem.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

#include "ShopSystem.h"
#include "SimulationCommands.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

static bool isOrderAction(const std::string& action) {
    return action.rfind("create order", 0) == 0 ||
           action.rfind("confirm payment", 0) == 0 ||
           action.rfind("pack order", 0) == 0 ||
           action.rfind("ship order", 0) == 0 ||
           action.rfind("deliver order", 0) == 0;
}

ShopSystemCore::ShopSystemCore(std::unique_ptr<BusinessRules> rules, int operatorCount)
    : rules_(std::move(rules)), operatorCount_(operatorCount) {
    logger_ = std::make_shared<LoggingProxy>();
    resetShop();
}

void ShopSystemCore::resetShop() {
    mediator_ = std::make_unique<OrderMediator>(50, 20);
    facade_ = std::make_unique<ShopFacade>(*mediator_, logger_);
    shopChain_ = buildDefaultCommandChain();
    simChain_ = buildSimulationChain(shopChain_.get());
}

void ShopSystemCore::startSimulation() {
    if (gameActive_) throw std::runtime_error("Симуляция уже запущена");
    resetShop();
    gameActive_ = true;
    turns_ = 0;
    ordersThisTurn_ = 0;
    currentOperator_ = 0;
    scores_.assign(operatorCount_, 0);
    budget_ = rules_->getStartingBudget();
    rules_->setup(*this);
    logInfo("SIM", "Simulation started: " + rules_->getName());
}

void ShopSystemCore::endSimulation() {
    if (!gameActive_) return;
    gameActive_ = false;
    logInfo("SIM", "Simulation ended");
}

void ShopSystemCore::processAction(const std::string& action) {
    if (!gameActive_ && action != "start_simulation") {
        logInfo("SIM", "Симуляция не запущена");
        return;
    }

    try {
        auto simCmd = simChain_->handle(action);
        if (!simCmd) return;

        SimulationContext ctx{this, facade_.get()};
        std::string result = simCmd->execute(ctx);
        std::cout << result << std::endl;
        if (logger_) logger_->log(LogEvent("INFO", "SIM", result));

        if (gameActive_ && isOrderAction(action)) {
            if (action.rfind("create order", 0) == 0) {
                if (ordersThisTurn_ >= rules_->getMaxOrdersPerTurn()) {
                    throw std::runtime_error("Лимит заказов за ход превышен");
                }
                ordersThisTurn_++;
            }
            addScore(currentOperator_, 10);
        }

        if (gameActive_ && isVictory()) {
            gameActive_ = false;
            logInfo("SIM", "VICTORY: " + rules_->getName());
            std::cout << "[ПОБЕДА] Условия победы выполнены!\n";
        } else if (gameActive_ && isDefeat()) {
            gameActive_ = false;
            logInfo("SIM", "DEFEAT: " + rules_->getName());
            std::cout << "[ПОРАЖЕНИЕ] Условия поражения выполнены!\n";
        }
    } catch (const std::exception& e) {
        if (logger_) logger_->log(LogEvent("ERROR", "SIM", e.what()));
        std::cout << "[ОШИБКА] " << e.what() << std::endl;
    }
}

void ShopSystemCore::nextTurn() {
    if (!gameActive_) return;

    ordersThisTurn_ = 0;
    turns_++;

    if (isVictory()) {
        gameActive_ = false;
        logInfo("SIM", "VICTORY (nextTurn): " + rules_->getName());
        std::cout << "[ПОБЕДА] Условия победы выполнены!\n";
        return;
    }
    if (isDefeat()) {
        gameActive_ = false;
        logInfo("SIM", "DEFEAT (nextTurn): " + rules_->getName());
        std::cout << "[ПОРАЖЕНИЕ] Условия поражения выполнены!\n";
        return;
    }

    currentOperator_ = (currentOperator_ + 1) % operatorCount_;
    logInfo("SIM", "Turn passed to operator #" + std::to_string(currentOperator_ + 1));
}

void ShopSystemCore::run() {
    startSimulation();
    std::string line;

    while (gameActive_) {
        std::cout << "\n[Оператор #" << (currentOperator_ + 1) << "] shop> ";
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;
        if (line == "exit" || line == "quit") break;

        processAction(line);

        if (gameActive_ && line != "next_turn" &&
            line != "start_simulation" && line != "end_simulation") {
            nextTurn();
        }
    }

    if (gameActive_) endSimulation();
}

bool ShopSystemCore::isVictory() const {
    return rules_->checkVictory(*this);
}

bool ShopSystemCore::isDefeat() const {
    return rules_->checkDefeat(*this);
}

int ShopSystemCore::getCurrentOperator() const {
    return currentOperator_;
}

int ShopSystemCore::getOrdersProcessed() const {
    return mediator_->getOrderManager().getPaidOrdersCount();
}

double ShopSystemCore::getTurnoverRub() const {
    return mediator_->getOrderManager().getTurnover().getValue() / 100.0;
}

int ShopSystemCore::getTotalStock() const {
    return mediator_->getTotalStock();
}

void ShopSystemCore::addScore(int operatorIndex, int points) {
    if (operatorIndex >= 0 && operatorIndex < static_cast<int>(scores_.size())) {
        scores_[operatorIndex] += points;
    }
}

int ShopSystemCore::getScore(int operatorIndex) const {
    if (operatorIndex >= 0 && operatorIndex < static_cast<int>(scores_.size())) {
        return scores_[operatorIndex];
    }
    return 0;
}

void ShopSystemCore::logInfo(const std::string& source, const std::string& message) {
    if (logger_) {
        logger_->log(LogEvent("INFO", source, message));
    }
}
