//
//  BusinessRules.h
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

#pragma once
#include <string>
#include "ShopContext.h"

class BusinessRules {
public:
    virtual ~BusinessRules() = default;
    virtual std::string getName() const = 0;
    virtual void setup(IShopContext& system) = 0;
    virtual bool checkVictory(const IShopContext& system) const = 0;
    virtual bool checkDefeat(const IShopContext& system) const = 0;
    virtual int getMaxOrdersPerTurn() const = 0;
    virtual double getStartingBudget() const = 0;
};

class B2CRules : public BusinessRules {
public:
    std::string getName() const override;
    void setup(IShopContext& system) override;
    bool checkVictory(const IShopContext& system) const override;
    bool checkDefeat(const IShopContext& system) const override;
    int getMaxOrdersPerTurn() const override;
    double getStartingBudget() const override;
};

class B2BRules : public BusinessRules {
    int maxTurns_ = 100;
public:
    std::string getName() const override;
    void setup(IShopContext& system) override;
    bool checkVictory(const IShopContext& system) const override;
    bool checkDefeat(const IShopContext& system) const override;
    int getMaxOrdersPerTurn() const override;
    double getStartingBudget() const override;
};
