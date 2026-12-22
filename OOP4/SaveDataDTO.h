//
//  SaveDataDTO.h
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

#pragma once
#include <string>
#include <vector>
#include <cstdint>

struct ProductData {
    int id = 0;
    std::string type;
    std::string name;
    std::string category;
    std::int64_t price = 0;
    int quantity = 0;
    double weight = 0.0;
    std::string manufacturer = "DefaultBrand";
    std::string baseCharacteristics = "Standard";
};

struct WarehouseStockData {
    std::string warehouseId;
    int productId = 0;
    int quantity = 0;
    int reserved = 0;
};

struct OrderItemData {
    int productId = 0;
    std::string type;
    std::string name;
    std::string category;
    std::int64_t priceAtOrder = 0;
    double weight = 0.0;
    int quantity = 0;
    bool isGift = false;
};

struct OrderData {
    int id = 0;
    std::string customer;
    std::vector<OrderItemData> items;
    std::string status;
    std::string deliveryType;
    std::vector<std::string> appliedDiscounts;
    std::int64_t goodsPrice = 0;
    std::int64_t deliveryCost = 0;
    std::int64_t cashback = 0;
    std::int64_t paidAmount = 0;
    bool isPaid = false;
    bool hasGift = false;
    std::string createdAt = "2026-12-21";
};

struct DiscountData {
    std::string type;
    int percent = 0;
    int cashbackRate = 0;
    bool isActive = true;
    std::string validUntil = "2026-12-31";
};

struct ShopSettingsData {
    int maxActiveOrders = 5;
    size_t warehouseLoadLimit = 50;
    size_t backupWarehouseLimit = 20;
    std::string defaultDeliveryType = "courier";
    std::string region = "RU-SPE";
    double vatRate = 20.0;
};
