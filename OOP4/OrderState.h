//
//  OrderState.h
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

#pragma once
#include <string>
#include <memory>

class Order;

class OrderState {
public:
    virtual ~OrderState() = default;
    virtual std::string getName() const = 0;
    virtual void handleAction(Order& order, const std::string& action) = 0;
    virtual void enter(Order& order) { (void)order; }
    virtual void exit(Order& order) { (void)order; }
};

class CreatedState : public OrderState {
public:
    std::string getName() const override { return "CREATED"; }
    void handleAction(Order& order, const std::string& action) override;
};

class PaidState : public OrderState {
public:
    std::string getName() const override { return "PAID"; }
    void handleAction(Order& order, const std::string& action) override;
};

class PackedState : public OrderState {
public:
    std::string getName() const override { return "PACKED"; }
    void handleAction(Order& order, const std::string& action) override;
};

class ShippedState : public OrderState {
public:
    std::string getName() const override { return "SHIPPED"; }
    void handleAction(Order& order, const std::string& action) override;
};

class DeliveredState : public OrderState {
public:
    std::string getName() const override { return "DELIVERED"; }
    void handleAction(Order& order, const std::string& action) override;
};

class CancelledState : public OrderState {
public:
    std::string getName() const override { return "CANCELLED"; }
    void handleAction(Order& order, const std::string& action) override;
};
