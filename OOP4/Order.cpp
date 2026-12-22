//
//  Order.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//

#include "Order.h"
#include <stdexcept>
#include <sstream>

Order::Order(int id, std::string client)
    : id_(id), client_(std::move(client)), status_(OrderStatus::CREATED),
      state_(std::make_unique<CreatedState>()) {
    createdAt_ = LogEvent::getCurrentTimestamp();
}

void Order::addItem(int sourceProductId, std::unique_ptr<Product> prodSnapshot, int qty) {
    if (status_ != OrderStatus::CREATED) {
        throw std::runtime_error("Нельзя менять состав заказа после оплаты или отмены");
    }
    items_.push_back(std::make_unique<OrderItem>(sourceProductId, std::move(prodSnapshot), qty));
    recalculate();
}

void Order::addGift(std::unique_ptr<Product> gift) {
    if (!hasGift_) {
        items_.push_back(std::make_unique<OrderItem>(-1, std::move(gift), 1));
        hasGift_ = true;
    }
}

void Order::restoreGift(std::unique_ptr<Product> gift) {
    items_.push_back(std::make_unique<OrderItem>(-1, std::move(gift), 1));
    hasGift_ = true;
}

void Order::applyDiscount(std::unique_ptr<DiscountStrategy> discount) {
    if (status_ != OrderStatus::CREATED) {
        throw std::runtime_error("Нельзя применить акцию к заказу не в статусе CREATED");
    }
    discounts_.push_back(std::move(discount));
    recalculate();
}

void Order::setDelivery(std::unique_ptr<Delivery> delivery) {
    if (status_ != OrderStatus::CREATED) {
        throw std::runtime_error("Нельзя изменить доставку после оплаты или отмены");
    }
    delivery_ = std::move(delivery);
    recalculate();
}

void Order::removeObserver(OrderObserver* obs) {
    observers_.erase(std::remove(observers_.begin(), observers_.end(), obs), observers_.end());
}

void Order::setState(std::unique_ptr<OrderState> newState) {
    if (state_) state_->exit(*this);
    state_ = std::move(newState);
    if (state_) state_->enter(*this);
}

void Order::handleAction(const std::string& action) {
    if (!state_) throw std::runtime_error("Состояние заказа не задано");
    state_->handleAction(*this, action);
}

void Order::restoreStatus(OrderStatus s) {
    status_ = s;
    switch (s) {
        case OrderStatus::CREATED:   state_ = std::make_unique<CreatedState>(); break;
        case OrderStatus::PAID:      state_ = std::make_unique<PaidState>(); break;
        case OrderStatus::PACKED:    state_ = std::make_unique<PackedState>(); break;
        case OrderStatus::SHIPPED:   state_ = std::make_unique<ShippedState>(); break;
        case OrderStatus::DELIVERED: state_ = std::make_unique<DeliveredState>(); break;
        case OrderStatus::CANCELLED: state_ = std::make_unique<CancelledState>(); break;
    }
}

void Order::markPaid() {
    if (isPaid_) return;
    recalculate();
    paidAmount_ = Price(totalGoodsPrice_.getValue() + deliveryCost_.getValue());
    isPaid_ = true;
    OrderStatus old = status_;
    status_ = OrderStatus::PAID;
    if (context_) context_->onOrderStatusChanged(*this, old, status_);
    for (auto* o : observers_) o->onStatusChanged(id_, old, status_);
}

void Order::markPacked() {
    OrderStatus old = status_;
    status_ = OrderStatus::PACKED;
    if (context_) context_->onOrderStatusChanged(*this, old, status_);
    for (auto* o : observers_) o->onStatusChanged(id_, old, status_);
}

void Order::markShipped() {
    if (context_) {
        context_->shipOrderItems(*this);
    }
    OrderStatus old = status_;
    status_ = OrderStatus::SHIPPED;
    if (context_) context_->onOrderStatusChanged(*this, old, status_);
    for (auto* o : observers_) o->onStatusChanged(id_, old, status_);
}

void Order::markDelivered() {
    OrderStatus old = status_;
    status_ = OrderStatus::DELIVERED;
    if (context_) context_->onOrderStatusChanged(*this, old, status_);
    for (auto* o : observers_) o->onStatusChanged(id_, old, status_);
}

void Order::markCancelled() {
    if (context_) context_->releaseReservation(*this);
    if (isPaid_) {
        paidAmount_ = Price(0);
        isRefunded_ = true;
    }
    OrderStatus old = status_;
    status_ = OrderStatus::CANCELLED;
    if (context_) context_->onOrderStatusChanged(*this, old, status_);
    for (auto* o : observers_) o->onStatusChanged(id_, old, status_);
}

void Order::recalculate() {
    if (isPaid_) return;

    std::int64_t goodsSum = 0;
    for (const auto& item : items_) {
        goodsSum += item->getTotalPrice();
    }
    totalGoodsPrice_ = Price(goodsSum);
    cashback_ = Price(0);

    if (delivery_) {
        if (!delivery_->isAvailable(*this)) {
            throw std::runtime_error("Доставка недоступна для текущего веса заказа #" + std::to_string(id_));
        }
        deliveryCost_ = delivery_->getCost(*this);
    } else {
        deliveryCost_ = Price(0);
    }

    for (const auto& d : discounts_) {
        d->apply(*this);
    }
}

Price Order::getTotalPrice() const {
    if (isPaid_) return paidAmount_;
    return Price(totalGoodsPrice_.getValue() + deliveryCost_.getValue());
}

double Order::getTotalWeight() const {
    double w = 0.0;
    for (const auto& item : items_) {
        w += item->getTotalWeight();
    }
    return w;
}

std::ostream& operator<<(std::ostream& os, const Order& order) {
    os << "Order #" << order.id_
       << " [client=" << order.client_
       << ", status=" << statusToString(order.status_)
       << ", goods=" << (order.totalGoodsPrice_.getValue() / 100.0) << " RUB"
       << ", delivery=" << (order.deliveryCost_.getValue() / 100.0) << " RUB"
       << ", total=" << (order.getTotalPrice().getValue() / 100.0) << " RUB"
       << ", weight=" << order.getTotalWeight() << " kg]";
    return os;
}
