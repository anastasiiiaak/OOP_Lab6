//
//  DeliveryProxy.h
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//
#pragma once
#include <memory>
#include <map>
#include <string>
#include "Delivery.h"

class Order;

class DeliveryProxy : public Delivery {
    std::unique_ptr<Delivery> realDelivery_;
    mutable std::map<std::string, Price> cache_;
    mutable int cacheHits_ = 0;
    bool forceUnavailable_ = false;

    std::string buildCacheKey(const Order& order) const;
public:
    explicit DeliveryProxy(std::unique_ptr<Delivery> delivery)
        : realDelivery_(std::move(delivery)) {}

    void setForceUnavailable(bool v) { forceUnavailable_ = v; }

    Price getCost(const Order& order) const override;
    bool isAvailable(const Order& order) const override;
    bool isAvailableForWeight(double totalWeightKg) const override;
    std::string getTypeCode() const override { return realDelivery_->getTypeCode(); }
    std::string getName() const override { return realDelivery_->getName() + " (Proxy)"; }
    std::string getEstimatedTime() const override { return realDelivery_->getEstimatedTime(); }
    int getCacheHits() const { return cacheHits_; }
};
