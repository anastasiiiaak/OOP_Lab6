//
//  ShopContext.h
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

#pragma once
#include <string>

class ShopFacade;
class OrderMediator;

class IShopContext {
public:
    virtual ~IShopContext() = default;
    virtual ShopFacade& getFacade() = 0;
    virtual OrderMediator& getMediator() = 0;
    virtual int getOrdersProcessed() const = 0;
    virtual double getTurnoverRub() const = 0;
    virtual double getBudget() const = 0;
    virtual void setBudget(double b) = 0;
    virtual int getTurns() const = 0;
    virtual int getTotalStock() const = 0;
    virtual int getCurrentOperator() const = 0;
    virtual int getOperatorCount() const = 0;
    virtual void addScore(int operatorIndex, int points) = 0;
    virtual int getScore(int operatorIndex) const = 0;
    virtual void logInfo(const std::string& source, const std::string& message) = 0;
};
