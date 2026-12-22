//
//  ShopSystem.h
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//
#pragma once
#include <memory>
#include <string>
#include <vector>
#include "IShopSimulation.h"
#include "ShopContext.h"
#include "BusinessRules.h"
#include "OrderMediator.h"
#include "ShopFacade.h"
#include "CommandParserChain.h"
#include "SimulationCommands.h"
#include "Logging.h"

class ShopSystemCore : public IShopSimulation, public IShopContext {
    std::unique_ptr<BusinessRules> rules_;
    std::unique_ptr<OrderMediator> mediator_;
    std::unique_ptr<ShopFacade> facade_;
    std::shared_ptr<LoggingProxy> logger_;
    std::unique_ptr<CommandHandler> shopChain_;
    std::unique_ptr<SimCommandHandler> simChain_;

    int currentOperator_ = 0;
    int operatorCount_ = 1;
    bool gameActive_ = false;
    int turns_ = 0;
    int ordersThisTurn_ = 0;
    double budget_ = 0.0;
    std::vector<int> scores_;

    void resetShop();

public:
    ShopSystemCore(std::unique_ptr<BusinessRules> rules, int operatorCount);

    void startSimulation() override;
    void endSimulation() override;
    void run() override;
    void nextTurn() override;
    void processAction(const std::string& action) override;
    bool isVictory() const override;
    bool isDefeat() const override;
    int getCurrentOperator() const override;

    ShopFacade& getFacade() override { return *facade_; }
    OrderMediator& getMediator() override { return *mediator_; }
    int getOrdersProcessed() const override;
    double getTurnoverRub() const override;
    double getBudget() const override { return budget_; }
    void setBudget(double b) override { budget_ = b; }
    int getTurns() const override { return turns_; }
    int getTotalStock() const override;
    int getOperatorCount() const override { return operatorCount_; }
    void addScore(int operatorIndex, int points) override;
    int getScore(int operatorIndex) const override;
    void logInfo(const std::string& source, const std::string& message) override;

    std::vector<int> getScores() const { return scores_; }
};

template <typename Rules, int OperatorsCount>
class ShopSystem : public IShopSimulation, public IShopContext {
    static std::unique_ptr<ShopSystem> instance_;
    ShopSystemCore core_;
public:
    ShopSystem() : core_(std::make_unique<Rules>(), OperatorsCount) {}

    static ShopSystem& getInstance() {
        if (!instance_) instance_ = std::unique_ptr<ShopSystem>(new ShopSystem());
        return *instance_;
    }
    static void resetInstance() { instance_.reset(); }

    void startSimulation() override { core_.startSimulation(); }
    void endSimulation() override { core_.endSimulation(); }
    void run() override { core_.run(); }
    void nextTurn() override { core_.nextTurn(); }
    void processAction(const std::string& action) override { core_.processAction(action); }
    bool isVictory() const override { return core_.isVictory(); }
    bool isDefeat() const override { return core_.isDefeat(); }
    int getCurrentOperator() const override { return core_.getCurrentOperator(); }

    ShopFacade& getFacade() override { return core_.getFacade(); }
    OrderMediator& getMediator() override { return core_.getMediator(); }
    int getOrdersProcessed() const override { return core_.getOrdersProcessed(); }
    double getTurnoverRub() const override { return core_.getTurnoverRub(); }
    double getBudget() const override { return core_.getBudget(); }
    void setBudget(double b) override { core_.setBudget(b); }
    int getTurns() const override { return core_.getTurns(); }
    int getTotalStock() const override { return core_.getTotalStock(); }
    int getOperatorCount() const override { return core_.getOperatorCount(); }
    void addScore(int operatorIndex, int points) override { core_.addScore(operatorIndex, points); }
    int getScore(int operatorIndex) const override { return core_.getScore(operatorIndex); }
    void logInfo(const std::string& source, const std::string& message) override { core_.logInfo(source, message); }
};

template <typename Rules, int OperatorsCount>
std::unique_ptr<ShopSystem<Rules, OperatorsCount>> ShopSystem<Rules, OperatorsCount>::instance_;

template <typename Rules>
class ShopSystem<Rules, 2> : public IShopSimulation, public IShopContext {
    static std::unique_ptr<ShopSystem> instance_;
    ShopSystemCore core_;
public:
    ShopSystem() : core_(std::make_unique<Rules>(), 2) {}

    static ShopSystem& getInstance() {
        if (!instance_) instance_ = std::unique_ptr<ShopSystem>(new ShopSystem());
        return *instance_;
    }
    static void resetInstance() { instance_.reset(); }

    void startSimulation() override { core_.startSimulation(); }
    void endSimulation() override { core_.endSimulation(); }
    void run() override { core_.run(); }
    void nextTurn() override { core_.nextTurn(); }
    void processAction(const std::string& action) override { core_.processAction(action); }
    bool isVictory() const override { return core_.isVictory(); }
    bool isDefeat() const override { return core_.isDefeat(); }
    int getCurrentOperator() const override { return core_.getCurrentOperator(); }

    ShopFacade& getFacade() override { return core_.getFacade(); }
    OrderMediator& getMediator() override { return core_.getMediator(); }
    int getOrdersProcessed() const override { return core_.getOrdersProcessed(); }
    double getTurnoverRub() const override { return core_.getTurnoverRub(); }
    double getBudget() const override { return core_.getBudget(); }
    void setBudget(double b) override { core_.setBudget(b); }
    int getTurns() const override { return core_.getTurns(); }
    int getTotalStock() const override { return core_.getTotalStock(); }
    int getOperatorCount() const override { return core_.getOperatorCount(); }
    void addScore(int operatorIndex, int points) override { core_.addScore(operatorIndex, points); }
    int getScore(int operatorIndex) const override { return core_.getScore(operatorIndex); }
    void logInfo(const std::string& source, const std::string& message) override { core_.logInfo(source, message); }

    std::vector<int> getScores() const { return core_.getScores(); }
    bool isCompetitive() const { return true; }
};

template <typename Rules>
std::unique_ptr<ShopSystem<Rules, 2>> ShopSystem<Rules, 2>::instance_;
