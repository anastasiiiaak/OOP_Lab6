//
//  OrderMediator.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//
#pragma once
#include <unordered_map>
#include <vector>
#include <string>
#include <utility>
#include <memory>
#include "Warehouse.h"
#include "Factory.h"
#include "OrderManager.h"
#include "DeliveryProxy.h"
#include "Logging.h"

class StateSerializer;
class ShopSystemCore;

class ConsoleEventObserver : public OrderObserver {
    std::vector<std::string> eventLog_;
    std::shared_ptr<ILogger> logger_;
public:
    void setLogger(std::shared_ptr<ILogger> logger) { logger_ = std::move(logger); }
    void onStatusChanged(int orderId, OrderStatus oldStatus, OrderStatus newStatus) override;
    const std::vector<std::string>& getLog() const { return eventLog_; }
};

class OrderMediator : public IOrderContext {
    friend class StateSerializer;
    friend class ShopSystemCore;

    Warehouse mainWarehouse_;
    Warehouse backupWarehouse_;
    OrderManager orderManager_;
    ConsoleEventObserver observer_;

    std::unordered_map<int, int> reservedQuantities_;
    std::unordered_map<std::string, std::unique_ptr<ProductFactory>> factories_;
    std::shared_ptr<ILogger> logger_;
    std::vector<std::string> activeDiscounts_;

    int getReservedQty(int productId) const;
    int getAvailableQty(const Product* product) const;
    std::unique_ptr<Delivery> createDeliveryWithProxy(const std::string& type) const;
    void releaseOrderReservation(const Order& order);

public:
    explicit OrderMediator(size_t mainCapacity = 50, size_t backupCapacity = 20);
    void setLogger(std::shared_ptr<ILogger> logger);

    std::unique_ptr<DiscountStrategy> createDiscount(const std::string& code) const;
    int createAndAddProduct(const std::string& type, Price price, int qty, double weight);
    int createAndAddCustomProduct(const std::string& type, const std::string& name,
                                  Price price, int qty, double weight);
    void updateProductPrice(int productId, Price newPrice);
    void changeProductQuantity(int productId, int delta);
    void transferProductBetweenWarehouses(int productId, const std::string& fromWh, const std::string& toWh);
    void removeProduct(int productId);
    void activateShopDiscount(const std::string& type, int param);

    int createOrder(const std::string& client,
                    const std::vector<std::pair<int, int>>& itemsSpec,
                    const std::string& deliveryType,
                    const std::vector<std::string>& discountCodes);
    void confirmPayment(int orderId);
    void packOrder(int orderId);
    void shipOrder(int orderId);
    void deliverOrder(int orderId);
    void cancelOrder(int orderId);

    void releaseReservation(const Order& order) override;
    void shipOrderItems(const Order& order) override;
    void onOrderStatusChanged(Order& order, OrderStatus oldStatus, OrderStatus newStatus) override;

    std::string formatProductsReport() const;
    std::string formatOrdersReport() const;
    std::string formatStatisticsReport() const;
    std::string formatSettingsReport() const;

    int getTotalStock() const;
    int getReservedQtyForMemento(int id) const { return getReservedQty(id); }

    Warehouse& getMainWarehouse() { return mainWarehouse_; }
    Warehouse& getBackupWarehouse() { return backupWarehouse_; }
    OrderManager& getOrderManager() { return orderManager_; }
    const OrderManager& getOrderManager() const { return orderManager_; }
};
