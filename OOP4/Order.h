//
//  Order.h
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include "Product.h"
#include "Delivery.h"
#include "Discount.h"
#include "Logging.h"
#include "OrderState.h"

enum class OrderStatus { CREATED, PAID, PACKED, SHIPPED, DELIVERED, CANCELLED };

inline std::string statusToString(OrderStatus s) {
    switch (s) {
        case OrderStatus::CREATED:   return "CREATED";
        case OrderStatus::PAID:      return "PAID";
        case OrderStatus::PACKED:    return "PACKED";
        case OrderStatus::SHIPPED:   return "SHIPPED";
        case OrderStatus::DELIVERED: return "DELIVERED";
        case OrderStatus::CANCELLED: return "CANCELLED";
    }
    return "UNKNOWN";
}

class Order;

class IOrderContext {
public:
    virtual ~IOrderContext() = default;
    virtual void releaseReservation(const Order& order) = 0;
    virtual void shipOrderItems(const Order& order) = 0;
    virtual void onOrderStatusChanged(Order& order, OrderStatus oldStatus, OrderStatus newStatus) = 0;
};

class OrderObserver {
public:
    virtual ~OrderObserver() = default;
    virtual void onStatusChanged(int orderId, OrderStatus oldStatus, OrderStatus newStatus) = 0;
};

class OrderItem {
public:
    int sourceProductId;
    std::unique_ptr<Product> productSnapshot;
    int quantity;

    OrderItem(int prodId, std::unique_ptr<Product> prod, int qty)
        : sourceProductId(prodId), productSnapshot(std::move(prod)), quantity(qty) {}

    std::int64_t getTotalPrice() const {
        return productSnapshot->getPrice().getValue() * quantity;
    }
    double getTotalWeight() const {
        return productSnapshot->getWeight().getValue() * quantity;
    }
};

class Order {
    friend class StateSerializer;
    friend class ShopSystemCore;

    int id_;
    std::string client_;
    OrderStatus status_;
    std::unique_ptr<OrderState> state_;
    IOrderContext* context_ = nullptr;
    std::shared_ptr<ILogger> logger_;

    std::vector<std::unique_ptr<OrderItem>> items_;
    std::unique_ptr<Delivery> delivery_;
    std::vector<std::unique_ptr<DiscountStrategy>> discounts_;
    std::vector<std::string> discountCodes_;
    std::string createdAt_;
    std::string deliveryType_ = "courier";

    Price totalGoodsPrice_{0}, deliveryCost_{0}, cashback_{0}, paidAmount_{0};
    bool isPaid_ = false, hasGift_ = false, isRefunded_ = false;
    std::vector<OrderObserver*> observers_;

public:
    Order(int id, std::string client);

    void setContext(IOrderContext* ctx) { context_ = ctx; }
    void setLogger(std::shared_ptr<ILogger> logger) { logger_ = std::move(logger); }

    int getId() const { return id_; }
    std::string getClient() const { return client_; }
    OrderStatus getStatus() const { return status_; }
    bool isPaid() const { return isPaid_; }
    Price getPaidAmount() const { return paidAmount_; }
    Price getCashback() const { return cashback_; }
    Price getGoodsPrice() const { return totalGoodsPrice_; }
    Price getDeliveryCost() const { return deliveryCost_; }
    const std::vector<std::unique_ptr<OrderItem>>& getItems() const { return items_; }
    const Delivery* getDelivery() const { return delivery_.get(); }
    std::string getCreatedAt() const { return createdAt_; }
    std::string getDeliveryType() const { return deliveryType_; }
    bool hasGift() const { return hasGift_; }
    bool isRefunded() const { return isRefunded_; }
    const std::vector<std::string>& getDiscountCodes() const { return discountCodes_; }

    void setCreatedAt(const std::string& s) { createdAt_ = s; }
    void setDeliveryType(const std::string& t) { deliveryType_ = t; }
    void addDiscountCode(const std::string& c) { discountCodes_.push_back(c); }

    void addItem(int sourceProductId, std::unique_ptr<Product> prodSnapshot, int qty);
    void addGift(std::unique_ptr<Product> gift);
    void restoreGift(std::unique_ptr<Product> gift);
    void applyDiscount(std::unique_ptr<DiscountStrategy> discount);
    void setDelivery(std::unique_ptr<Delivery> delivery);
    void recalculate(); // <-- ЭТА СТРОКА ОБЯЗАТЕЛЬНА

    void addObserver(OrderObserver* obs) { observers_.push_back(obs); }
    void removeObserver(OrderObserver* obs);
    void handleAction(const std::string& action);
    void setState(std::unique_ptr<OrderState> newState);
    void restoreStatus(OrderStatus s);
    void restoreState(std::unique_ptr<OrderState> st) { state_ = std::move(st); }

    void markPaid();
    void markPacked();
    void markShipped();
    void markDelivered();
    void markCancelled();

    void setGoodsPrice(Price p) { totalGoodsPrice_ = p; }
    void setDeliveryCost(Price p) { deliveryCost_ = p; }
    void setCashback(Price p) { cashback_ = p; }
    void setPaidAmount(Price p) { paidAmount_ = p; }
    void setIsPaid(bool v) { isPaid_ = v; }
    void setHasGift(bool v) { hasGift_ = v; }
    void setIsRefunded(bool v) { isRefunded_ = v; }

    Price getTotalPrice() const;
    double getTotalWeight() const;

    friend std::ostream& operator<<(std::ostream& os, const Order& order);
};
