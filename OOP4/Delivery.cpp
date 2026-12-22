//
//  Delivery.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//

#include "Delivery.h"
#include "Order.h"
#include <stdexcept>

Price CourierDelivery::getCost(const Order& order) const {
    if (!isAvailable(order)) throw std::runtime_error("Курьерская доставка недоступна (вес > 20 кг)");
    return Price(50000);
}
bool CourierDelivery::isAvailable(const Order& order) const {
    return isAvailableForWeight(order.getTotalWeight());
}
bool CourierDelivery::isAvailableForWeight(double w) const { return w <= 20.0; }
std::string CourierDelivery::getName() const { return "Курьер"; }

Price PostDelivery::getCost(const Order& order) const {
    if (!isAvailable(order)) throw std::runtime_error("Почтовая доставка недоступна (вес > 10 кг)");
    return Price(20000);
}
bool PostDelivery::isAvailable(const Order& order) const {
    return isAvailableForWeight(order.getTotalWeight());
}
bool PostDelivery::isAvailableForWeight(double w) const { return w <= 10.0; }
std::string PostDelivery::getName() const { return "Почта"; }

Price PickupDelivery::getCost(const Order& order) const {
    (void)order;
    return Price(0);
}
bool PickupDelivery::isAvailable(const Order& order) const {
    (void)order;
    return true;
}
bool PickupDelivery::isAvailableForWeight(double) const { return true; }
std::string PickupDelivery::getName() const { return "Самовывоз"; }
