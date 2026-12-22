//
//  Factory.h
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//

#pragma once
#include <memory>
#include "Product.h"

class ProductFactory {
public:
    virtual ~ProductFactory() = default;
    virtual std::unique_ptr<Product> createProduct(std::int64_t price, int quantity, double weight) const = 0;
};

class SmartphoneFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(std::int64_t p, int q, double w) const override {
        return std::make_unique<Smartphone>(p, q, w);
    }
};
class LaptopFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(std::int64_t p, int q, double w) const override {
        return std::make_unique<Laptop>(p, q, w);
    }
};
class TShirtFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(std::int64_t p, int q, double w) const override {
        return std::make_unique<TShirt>(p, q, w);
    }
};
class JacketFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(std::int64_t p, int q, double w) const override {
        return std::make_unique<Jacket>(p, q, w);
    }
};
class MilkFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(std::int64_t p, int q, double w) const override {
        return std::make_unique<Milk>(p, q, w);
    }
};
class BreadFactory : public ProductFactory {
public:
    std::unique_ptr<Product> createProduct(std::int64_t p, int q, double w) const override {
        return std::make_unique<Bread>(p, q, w);
    }
};
