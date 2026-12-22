//
//  DeliveryProxy.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//

#include "DeliveryProxy.h"
#include "Order.h"
#include <stdexcept>
#include <cmath>

std::string DeliveryProxy::buildCacheKey(const Order& order) const {
    long long grams = std::llround(order.getTotalWeight() * 1000.0);
    return realDelivery_->getName() + "_w" + std::to_string(grams) + "_v1";
}

bool DeliveryProxy::isAvailable(const Order& order) const {
    if (forceUnavailable_) return false;
    return realDelivery_->isAvailable(order);
}

bool DeliveryProxy::isAvailableForWeight(double totalWeightKg) const {
    if (forceUnavailable_) return false;
    return realDelivery_->isAvailableForWeight(totalWeightKg);
}

Price DeliveryProxy::getCost(const Order& order) const {
    if (!isAvailable(order)) {
        throw std::runtime_error("Доставка «" + realDelivery_->getName() + "» недоступна для заказа #" + std::to_string(order.getId()));
    }
    std::string key = buildCacheKey(order);
    auto it = cache_.find(key);
    if (it != cache_.end()) {
        ++cacheHits_;
        return it->second;
    }
    Price calculated = realDelivery_->getCost(order);
    cache_[key] = calculated;
    return calculated;
}
