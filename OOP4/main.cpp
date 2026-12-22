//
//  main.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//
#include <iostream>
#include "ShopSystem.h"
#include "BusinessRules.h"

static void scenario1_B2C_1op() {
    std::cout << "\n=== СЦЕНАРИЙ 1: B2C, 1 оператор ===\n";
    ShopSystem<B2CRules, 1>::resetInstance();
    auto& sys = ShopSystem<B2CRules, 1>::getInstance();
    sys.startSimulation();

    for (int i = 0; i < 20 && !sys.isVictory() && !sys.isDefeat(); ++i) {
        int pid = (i % 12) + 1;
        std::string cmd = "create order \"Клиент" + std::to_string(i + 1) + "\" " +
                          std::to_string(pid) + ":1 courier";
        sys.processAction(cmd);
        sys.processAction("confirm payment " + std::to_string(i + 1));
        sys.nextTurn();
    }

    std::cout << "Итог B2C: victory=" << sys.isVictory()
              << ", defeat=" << sys.isDefeat()
              << ", оплачено заказов=" << sys.getOrdersProcessed() << "\n";
    sys.endSimulation();
}

static void scenario2_B2B_1op() {
    std::cout << "\n=== СЦЕНАРИЙ 2: B2B, 1 оператор ===\n";
    ShopSystem<B2BRules, 1>::resetInstance();
    auto& sys = ShopSystem<B2BRules, 1>::getInstance();
    sys.startSimulation();

    sys.processAction("create order \"Опт\" 1:10 courier");
    sys.processAction("confirm payment 1");
    sys.nextTurn();

    std::cout << "Итог B2B: victory=" << sys.isVictory()
              << ", оборот=" << sys.getTurnoverRub() << " руб.\n";
    sys.endSimulation();
}

static void scenario3_B2C_2op() {
    std::cout << "\n=== СЦЕНАРИЙ 3: B2C, 2 оператора ===\n";
    ShopSystem<B2CRules, 2>::resetInstance();
    auto& sys = ShopSystem<B2CRules, 2>::getInstance();
    sys.startSimulation();

    for (int i = 0; i < 6 && !sys.isVictory() && !sys.isDefeat(); ++i) {
        std::cout << "Ход оператора #" << (sys.getCurrentOperator() + 1) << "\n";
        int pid = (i % 12) + 1;
        sys.processAction("create order \"Клиент" + std::to_string(i + 1) + "\" " +
                          std::to_string(pid) + ":1 courier");
        sys.processAction("confirm payment " + std::to_string(i + 1));
        sys.nextTurn();
    }

    auto scores = sys.getScores();
    std::cout << "Очки операторов: ";
    for (size_t i = 0; i < scores.size(); ++i) {
        std::cout << "[" << i + 1 << "]=" << scores[i] << " ";
    }
    std::cout << "\n";
    sys.endSimulation();
}

static void scenario4_State() {
    std::cout << "\n=== СЦЕНАРИЙ 4: Состояния заказа ===\n";
    ShopSystem<B2CRules, 1>::resetInstance();
    auto& sys = ShopSystem<B2CRules, 1>::getInstance();
    sys.startSimulation();

    sys.processAction("create order \"Состояния\" 1:1 courier");
    sys.processAction("confirm payment 1");
    sys.processAction("pack order 1");
    sys.processAction("ship order 1");
    sys.processAction("deliver order 1");

    auto* o = sys.getMediator().getOrderManager().findById(1);
    if (o) {
        std::cout << "Финальный статус заказа #1: " << statusToString(o->getStatus()) << "\n";
    }
    sys.endSimulation();
}

static void scenario5_VictoryDefeat() {
    std::cout << "\n=== СЦЕНАРИЙ 5: Победа/поражение ===\n";
    ShopSystem<B2BRules, 1>::resetInstance();
    auto& sys = ShopSystem<B2BRules, 1>::getInstance();
    sys.startSimulation();

    for (int i = 0; i < 105 && !sys.isDefeat(); ++i) {
        sys.nextTurn();
    }

    std::cout << "B2B defeat по лимиту ходов: " << (sys.isDefeat() ? "да" : "нет") << "\n";
    sys.endSimulation();
}

int main() {
    setlocale(LC_ALL, "Russian");
    scenario1_B2C_1op();
    scenario2_B2B_1op();
    scenario3_B2C_2op();
    scenario4_State();
    scenario5_VictoryDefeat();
    return 0;
}
