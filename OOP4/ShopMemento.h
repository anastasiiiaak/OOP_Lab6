//
//  ShopMemento.h
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

#pragma once
#include <vector>
#include <string>
#include "SaveDataDTO.h"

class ShopMemento {
    std::vector<ProductData> productsData_;
    std::vector<WarehouseStockData> warehouseStock_;
    std::vector<OrderData> ordersData_;
    std::vector<DiscountData> activeDiscounts_;
    ShopSettingsData shopSettings_;
    int nextProductId_ = 1;
    int nextOrderId_ = 1;
    int version_ = 1;
    std::string checksum_;

public:
    ShopMemento() = default;
    ShopMemento(std::vector<ProductData> productsData,
                std::vector<WarehouseStockData> warehouseStock,
                std::vector<OrderData> ordersData,
                std::vector<DiscountData> activeDiscounts,
                ShopSettingsData shopSettings,
                int nextProductId,
                int nextOrderId,
                int version = 1,
                std::string checksum = "")
        : productsData_(std::move(productsData)),
          warehouseStock_(std::move(warehouseStock)),
          ordersData_(std::move(ordersData)),
          activeDiscounts_(std::move(activeDiscounts)),
          shopSettings_(std::move(shopSettings)),
          nextProductId_(nextProductId),
          nextOrderId_(nextOrderId),
          version_(version),
          checksum_(std::move(checksum)) {}

    const std::vector<ProductData>& getProductsData() const { return productsData_; }
    const std::vector<WarehouseStockData>& getWarehouseStock() const { return warehouseStock_; }
    const std::vector<OrderData>& getOrdersData() const { return ordersData_; }
    const std::vector<DiscountData>& getActiveDiscounts() const { return activeDiscounts_; }
    const ShopSettingsData& getShopSettings() const { return shopSettings_; }
    int getNextProductId() const { return nextProductId_; }
    int getNextOrderId() const { return nextOrderId_; }
    int getVersion() const { return version_; }
    const std::string& getChecksum() const { return checksum_; }

    void setChecksum(std::string cs) { checksum_ = std::move(cs); }

    std::string serializeToJson() const;
    static ShopMemento deserializeFromJson(const std::string& jsonStr, int version, const std::string& checksum);
};
