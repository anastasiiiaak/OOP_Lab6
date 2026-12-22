//
//  Warehouse.h
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//
#pragma once
#include <vector>
#include <memory>
#include <string>
#include <iostream>
#include "Product.h"
#include "Logging.h"

class StateSerializer;
class OrderMediator;

class WarehouseIterator {
    using InnerIt = std::vector<std::unique_ptr<Product>>::iterator;
    InnerIt current_;
public:
    explicit WarehouseIterator(InnerIt it) : current_(it) {}
    Product* operator*() const { return current_->get(); }
    Product* operator->() const { return current_->get(); }
    WarehouseIterator& operator++() { ++current_; return *this; }
    bool operator!=(const WarehouseIterator& other) const { return current_ != other.current_; }
};

class Warehouse {
    friend class StateSerializer;
    friend class OrderMediator;

    std::vector<std::unique_ptr<Product>> products_;
    size_t maxSize_;
    std::shared_ptr<ILogger> logger_;
public:
    explicit Warehouse(size_t maxSize);
    Warehouse(const Warehouse& other);
    Warehouse& operator=(const Warehouse& other);
    Warehouse(Warehouse&& other) noexcept;
    Warehouse& operator=(Warehouse&& other) noexcept;
    ~Warehouse() = default;

    void setLogger(std::shared_ptr<ILogger> logger) { logger_ = std::move(logger); }
    std::shared_ptr<ILogger> getLogger() const { return logger_; }

    size_t getMaxSize() const { return maxSize_; }
    void setMaxSize(size_t s) { maxSize_ = s; }
    void clear() { products_.clear(); }

    const std::vector<std::unique_ptr<Product>>& getProducts() const { return products_; }

    void addProduct(std::unique_ptr<Product> product);
    bool removeById(int id);
    void removeByIndex(size_t index);
    void transferProduct(int id, Warehouse& dest);

    Product* findById(int id) const;
    std::vector<Product*> findByCategory(const std::string& category) const;

    WarehouseIterator begin() { return WarehouseIterator(products_.begin()); }
    WarehouseIterator end() { return WarehouseIterator(products_.end()); }

    friend std::ostream& operator<<(std::ostream& os, const Warehouse& wh) {
        os << "Warehouse[max=" << wh.maxSize_ << ", products=[";
        for (size_t i = 0; i < wh.products_.size(); ++i) {
            if (i > 0) os << ", ";
            os << *wh.products_[i];
        }
        os << "]]";
        return os;
    }
};
