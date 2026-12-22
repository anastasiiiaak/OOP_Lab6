//
//  IShopSimulation.h
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

#pragma once
#include <string>

class IShopSimulation {
public:
    virtual ~IShopSimulation() = default;
    virtual void startSimulation() = 0;
    virtual void endSimulation() = 0;
    virtual void run() = 0;
    virtual void nextTurn() = 0;
    virtual void processAction(const std::string& action) = 0;
    virtual bool isVictory() const = 0;
    virtual bool isDefeat() const = 0;
    virtual int getCurrentOperator() const = 0;
};
