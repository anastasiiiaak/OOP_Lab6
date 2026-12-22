//
//  SimulationCommands.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

#include "SimulationCommands.h"
#include "ShopFacade.h"
#include <sstream>
#include <stdexcept>
#include <cctype>

static std::vector<std::string> simTokenizeLocal(const std::string& input) {
    std::vector<std::string> tokens;
    std::string cur;
    bool inQuotes = false;

    for (char c : input) {
        if (c == '"') {
            inQuotes = !inQuotes;
            continue;
        }
        if (std::isspace(static_cast<unsigned char>(c)) && !inQuotes) {
            if (!cur.empty()) {
                tokens.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(c);
        }
    }
    if (!cur.empty()) tokens.push_back(cur);
    return tokens;
}

std::string StartSimulationCommand::execute(SimulationContext& ctx) {
    ctx.sim->startSimulation();
    return "Симуляция запущена.";
}

std::string NextTurnCommand::execute(SimulationContext& ctx) {
    ctx.sim->nextTurn();
    return "Ход передан следующему оператору.";
}

std::string EndSimulationCommand::execute(SimulationContext& ctx) {
    ctx.sim->endSimulation();
    return "Симуляция остановлена.";
}

std::string ShopCommandAdapter::execute(SimulationContext& ctx) {
    if (!cmd_) return "";
    return cmd_->execute(*ctx.facade);
}

std::unique_ptr<ISimCommand> ControlSimHandler::handle(const std::string& rawInput) {
    auto tokens = simTokenizeLocal(rawInput);
    if (tokens.empty()) return nullptr;

    if (tokens[0] == "start_simulation") {
        if (tokens.size() != 1) throw std::invalid_argument("start_simulation не принимает аргументов");
        return std::make_unique<StartSimulationCommand>();
    }
    if (tokens[0] == "next_turn") {
        if (tokens.size() != 1) throw std::invalid_argument("next_turn не принимает аргументов");
        return std::make_unique<NextTurnCommand>();
    }
    if (tokens[0] == "end_simulation") {
        if (tokens.size() != 1) throw std::invalid_argument("end_simulation не принимает аргументов");
        return std::make_unique<EndSimulationCommand>();
    }

    if (next_) return next_->handle(rawInput);
    return nullptr;
}

std::unique_ptr<ISimCommand> ShopChainSimHandler::handle(const std::string& rawInput) {
    if (!shopChain_) return nullptr;
    auto cmd = shopChain_->handle(rawInput);
    if (!cmd) return nullptr;
    return std::make_unique<ShopCommandAdapter>(std::move(cmd));
}

std::unique_ptr<SimCommandHandler> buildSimulationChain(CommandHandler* shopChain) {
    auto control = std::make_unique<ControlSimHandler>();
    control->setNext(std::make_unique<ShopChainSimHandler>(shopChain));
    return control;
}
