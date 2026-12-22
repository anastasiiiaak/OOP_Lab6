//
//  OrderState.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

#include "OrderState.h"
#include "Order.h"
#include <stdexcept>

void CreatedState::handleAction(Order& order, const std::string& action) {
    if (action == "pay") {
        order.markPaid();
        order.setState(std::make_unique<PaidState>());
    } else if (action == "cancel") {
        order.markCancelled();
        order.setState(std::make_unique<CancelledState>());
    } else {
        throw std::runtime_error("В состоянии CREATED нельзя выполнить действие: " + action);
    }
}

void PaidState::handleAction(Order& order, const std::string& action) {
    if (action == "pack") {
        order.markPacked();
        order.setState(std::make_unique<PackedState>());
    } else if (action == "cancel") {
        order.markCancelled();
        order.setState(std::make_unique<CancelledState>());
    } else {
        throw std::runtime_error("В состоянии PAID нельзя выполнить действие: " + action);
    }
}

void PackedState::handleAction(Order& order, const std::string& action) {
    if (action == "ship") {
        order.markShipped();
        order.setState(std::make_unique<ShippedState>());
    } else if (action == "cancel") {
        order.markCancelled();
        order.setState(std::make_unique<CancelledState>());
    } else {
        throw std::runtime_error("В состоянии PACKED нельзя выполнить действие: " + action);
    }
}

void ShippedState::handleAction(Order& order, const std::string& action) {
    if (action == "deliver") {
        order.markDelivered();
        order.setState(std::make_unique<DeliveredState>());
    } else {
        throw std::runtime_error("В состоянии SHIPPED нельзя выполнить действие: " + action);
    }
}

void DeliveredState::handleAction(Order&, const std::string&) {
    // конечное состояние — действия игнорируются
}

void CancelledState::handleAction(Order&, const std::string&) {
    // терминальное состояние — действия игнорируются
}
