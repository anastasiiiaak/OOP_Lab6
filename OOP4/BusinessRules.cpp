//
//  BusinessRules.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

#include "BusinessRules.h"
#include "ShopFacade.h"
#include "OrderMediator.h"
#include "Logging.h"
#include <stdexcept>

// ---------- B2C ----------
std::string B2CRules::getName() const { return "B2C (розничный магазин)"; }

void B2CRules::setup(IShopContext& system) {
    ShopFacade& f = system.getFacade();
    // 12 товаров небольшими партиями (1-3 шт)
    f.addProduct("smartphone", Price(3000000), 2, 0.2);
    f.addProduct("smartphone", Price(4500000), 1, 0.25);
    f.addProduct("laptop", Price(6000000), 1, 1.5);
    f.addProduct("laptop", Price(8000000), 2, 2.0);
    f.addProduct("tshirt", Price(150000), 3, 0.15);
    f.addProduct("tshirt", Price(200000), 2, 0.2);
    f.addProduct("jacket", Price(500000), 1, 0.8);
    f.addProduct("jacket", Price(700000), 2, 1.0);
    f.addProduct("milk", Price(10000), 3, 1.0);
    f.addProduct("milk", Price(12000), 2, 0.95);
    f.addProduct("bread", Price(5000), 3, 0.5);
    f.addProduct("bread", Price(6000), 1, 0.4);
    system.setBudget(100000.0);
    system.logInfo("RULES", "B2C setup: 12 товаров, бюджет 100000 руб, цель 20 заказов");
}

bool B2CRules::checkVictory(const IShopContext& system) const {
    return system.getOrdersProcessed() >= 20;
}

bool B2CRules::checkDefeat(const IShopContext& system) const {
    return system.getBudget() <= 0.0 || system.getTotalStock() == 0;
}

int B2CRules::getMaxOrdersPerTurn() const { return 3; }
double B2CRules::getStartingBudget() const { return 100000.0; }

// ---------- B2B ----------
std::string B2BRules::getName() const { return "B2B (оптовый магазин)"; }

void B2BRules::setup(IShopContext& system) {
    ShopFacade& f = system.getFacade();
    // 4 товара крупными партиями от 10 шт
    f.addProduct("laptop", Price(5000000), 15, 2.0);
    f.addProduct("smartphone", Price(2500000), 20, 0.2);
    f.addProduct("tshirt", Price(100000), 30, 0.15);
    f.addProduct("jacket", Price(400000), 12, 0.9);
    system.setBudget(1000000.0);
    system.logInfo("RULES", "B2B setup: 4 товара крупными партиями, бюджет 1000000 руб, цель оборот 500000 руб");
}

bool B2BRules::checkVictory(const IShopContext& system) const {
    return system.getTurnoverRub() >= 500000.0;
}

bool B2BRules::checkDefeat(const IShopContext& system) const {
    return system.getTurns() >= maxTurns_ || system.getBudget() <= 0.0;
}

int B2BRules::getMaxOrdersPerTurn() const { return 5; }
double B2BRules::getStartingBudget() const { return 1000000.0; }
