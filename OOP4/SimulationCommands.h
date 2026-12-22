//
//  SimulationCommands.h
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//
#pragma once
#include <string>
#include <memory>
#include <vector>
#include "IShopSimulation.h"
#include "CommandParserChain.h"

class ShopFacade;

struct SimulationContext {
    IShopSimulation* sim;
    ShopFacade* facade;
};

class ISimCommand {
public:
    virtual ~ISimCommand() = default;
    virtual std::string execute(SimulationContext& ctx) = 0;
};

class StartSimulationCommand : public ISimCommand {
public:
    std::string execute(SimulationContext& ctx) override;
};

class NextTurnCommand : public ISimCommand {
public:
    std::string execute(SimulationContext& ctx) override;
};

class EndSimulationCommand : public ISimCommand {
public:
    std::string execute(SimulationContext& ctx) override;
};

class ShopCommandAdapter : public ISimCommand {
    std::unique_ptr<ICommand> cmd_;
public:
    explicit ShopCommandAdapter(std::unique_ptr<ICommand> cmd) : cmd_(std::move(cmd)) {}
    std::string execute(SimulationContext& ctx) override;
};

class SimCommandHandler {
protected:
    std::unique_ptr<SimCommandHandler> next_;
public:
    virtual ~SimCommandHandler() = default;
    void setNext(std::unique_ptr<SimCommandHandler> n) { next_ = std::move(n); }
    virtual std::unique_ptr<ISimCommand> handle(const std::string& rawInput) = 0;
};

class ControlSimHandler : public SimCommandHandler {
public:
    std::unique_ptr<ISimCommand> handle(const std::string& rawInput) override;
};

class ShopChainSimHandler : public SimCommandHandler {
    CommandHandler* shopChain_;
public:
    explicit ShopChainSimHandler(CommandHandler* chain) : shopChain_(chain) {}
    std::unique_ptr<ISimCommand> handle(const std::string& rawInput) override;
};

std::unique_ptr<SimCommandHandler> buildSimulationChain(CommandHandler* shopChain);
