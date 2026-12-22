//
//  Discount.h
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//
#pragma once
#include <string>

class Order;

class DiscountStrategy {
public:
    virtual ~DiscountStrategy() = default;
    virtual std::string getCode() const = 0;
    virtual std::string getName() const = 0;
    virtual void apply(Order& order) const = 0;
};

class PercentageDiscount : public DiscountStrategy {
    int percent_;
public:
    explicit PercentageDiscount(int p) : percent_(p) {}
    std::string getCode() const override { return "discount" + std::to_string(percent_); }
    std::string getName() const override;
    void apply(Order& order) const override;
};

class CashbackDiscount : public DiscountStrategy {
    int percent_;
public:
    explicit CashbackDiscount(int p) : percent_(p) {}
    std::string getCode() const override { return "cashback" + std::to_string(percent_); }
    std::string getName() const override;
    void apply(Order& order) const override;
};

class FreeDeliveryDiscount : public DiscountStrategy {
public:
    std::string getCode() const override { return "freedelivery"; }
    std::string getName() const override;
    void apply(Order& order) const override;
};

class GiftDiscount : public DiscountStrategy {
public:
    std::string getCode() const override { return "gift"; }
    std::string getName() const override;
    void apply(Order& order) const override;
};
