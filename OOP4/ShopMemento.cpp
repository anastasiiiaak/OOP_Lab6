//
//  ShopMemento.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

// ShopMemento.cpp
#include "ShopMemento.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <cctype>

namespace {
    std::string escapeJson(const std::string& s) {
        std::ostringstream o;
        for (unsigned char c : s) {
            switch (c) {
                case '"':  o << "\\\""; break;
                case '\\': o << "\\\\"; break;
                case '\n': o << "\\n"; break;
                case '\r': o << "\\r"; break;
                case '\t': o << "\\t"; break;
                default:   o << static_cast<char>(c); break;
            }
        }
        return o.str();
    }

    class JsonReader {
        const std::string& src_;
        size_t pos_ = 0;

        void skipWs() {
            while (pos_ < src_.size() && std::isspace(static_cast<unsigned char>(src_[pos_]))) ++pos_;
        }
    public:
        explicit JsonReader(const std::string& src) : src_(src) {}

        void expect(char ch) {
            skipWs();
            if (pos_ >= src_.size() || src_[pos_] != ch) {
                throw std::runtime_error(std::string("Ошибка JSON: ожидался символ '") + ch + "'");
            }
            ++pos_;
        }

        bool tryConsume(char ch) {
            skipWs();
            if (pos_ < src_.size() && src_[pos_] == ch) {
                ++pos_;
                return true;
            }
            return false;
        }

        std::string parseString() {
            expect('"');
            std::string res;
            while (pos_ < src_.size()) {
                char c = src_[pos_++];
                if (c == '"') return res;
                if (c == '\\') {
                    if (pos_ >= src_.size()) throw std::runtime_error("Незавершенная escape-последовательность в JSON");
                    char esc = src_[pos_++];
                    switch (esc) {
                        case '"':  res += '"'; break;
                        case '\\': res += '\\'; break;
                        case 'n':  res += '\n'; break;
                        case 'r':  res += '\r'; break;
                        case 't':  res += '\t'; break;
                        default:   res += esc; break;
                    }
                } else {
                    res += c;
                }
            }
            throw std::runtime_error("Незакрытая строка в JSON");
        }

        std::string parseKey() {
            std::string k = parseString();
            expect(':');
            return k;
        }

        std::int64_t parseInt64() {
            skipWs();
            size_t start = pos_;
            if (pos_ < src_.size() && (src_[pos_] == '-' || src_[pos_] == '+')) ++pos_;
            while (pos_ < src_.size() && std::isdigit(static_cast<unsigned char>(src_[pos_]))) ++pos_;
            if (start == pos_) throw std::runtime_error("Ожидалось целое число в JSON");
            return std::stoll(src_.substr(start, pos_ - start));
        }

        double parseDouble() {
            skipWs();
            size_t start = pos_;
            while (pos_ < src_.size() && (std::isdigit(static_cast<unsigned char>(src_[pos_])) ||
                   src_[pos_] == '.' || src_[pos_] == '-' || src_[pos_] == '+' || src_[pos_] == 'e' || src_[pos_] == 'E')) {
                ++pos_;
            }
            if (start == pos_) throw std::runtime_error("Ожидалось вещественное число в JSON");
            return std::stod(src_.substr(start, pos_ - start));
        }

        bool parseBool() {
            skipWs();
            if (src_.compare(pos_, 4, "true") == 0) { pos_ += 4; return true; }
            if (src_.compare(pos_, 5, "false") == 0) { pos_ += 5; return false; }
            throw std::runtime_error("Ожидалось булево значение в JSON");
        }

        void ensureEnd() {
            skipWs();
            if (pos_ != src_.size()) throw std::runtime_error("Лишние символы после корневого объекта JSON");
        }
    };

    ProductData parseProductDto(JsonReader& r) {
        ProductData pd;
        r.expect('{');
        while (!r.tryConsume('}')) {
            std::string k = r.parseKey();
            if (k == "id") pd.id = static_cast<int>(r.parseInt64());
            else if (k == "type") pd.type = r.parseString();
            else if (k == "name") pd.name = r.parseString();
            else if (k == "category") pd.category = r.parseString();
            else if (k == "price") pd.price = r.parseInt64();
            else if (k == "quantity") pd.quantity = static_cast<int>(r.parseInt64());
            else if (k == "weight") pd.weight = r.parseDouble();
            else if (k == "manufacturer") pd.manufacturer = r.parseString();
            else if (k == "baseCharacteristics") pd.baseCharacteristics = r.parseString();
            else throw std::runtime_error("Неизвестное поле в ProductData: " + k);
            r.tryConsume(',');
        }
        return pd;
    }

    WarehouseStockData parseStockDto(JsonReader& r) {
        WarehouseStockData ws;
        r.expect('{');
        while (!r.tryConsume('}')) {
            std::string k = r.parseKey();
            if (k == "warehouseId") ws.warehouseId = r.parseString();
            else if (k == "productId") ws.productId = static_cast<int>(r.parseInt64());
            else if (k == "quantity") ws.quantity = static_cast<int>(r.parseInt64());
            else throw std::runtime_error("Неизвестное поле в WarehouseStockData: " + k);
            r.tryConsume(',');
        }
        return ws;
    }

    DiscountData parseDiscountDto(JsonReader& r) {
        DiscountData dd;
        r.expect('{');
        while (!r.tryConsume('}')) {
            std::string k = r.parseKey();
            if (k == "type") dd.type = r.parseString();
            else if (k == "percent") dd.percent = static_cast<int>(r.parseInt64());
            else if (k == "cashbackRate") dd.cashbackRate = static_cast<int>(r.parseInt64());
            else if (k == "isActive") dd.isActive = r.parseBool();
            else if (k == "validUntil") dd.validUntil = r.parseString();
            else throw std::runtime_error("Неизвестное поле в DiscountData: " + k);
            r.tryConsume(',');
        }
        return dd;
    }

    ShopSettingsData parseSettingsDto(JsonReader& r) {
        ShopSettingsData st;
        r.expect('{');
        while (!r.tryConsume('}')) {
            std::string k = r.parseKey();
            if (k == "maxActiveOrders") st.maxActiveOrders = static_cast<int>(r.parseInt64());
            else if (k == "warehouseLoadLimit") st.warehouseLoadLimit = static_cast<size_t>(r.parseInt64());
            else if (k == "backupWarehouseLimit") st.backupWarehouseLimit = static_cast<size_t>(r.parseInt64());
            else if (k == "defaultDeliveryType") st.defaultDeliveryType = r.parseString();
            else if (k == "region") st.region = r.parseString();
            else if (k == "vatRate") st.vatRate = r.parseDouble();
            else throw std::runtime_error("Неизвестное поле в ShopSettingsData: " + k);
            r.tryConsume(',');
        }
        return st;
    }

    OrderItemData parseOrderItemDto(JsonReader& r) {
        OrderItemData it;
        r.expect('{');
        while (!r.tryConsume('}')) {
            std::string k = r.parseKey();
            if (k == "productId") it.productId = static_cast<int>(r.parseInt64());
            else if (k == "type") it.type = r.parseString();
            else if (k == "name") it.name = r.parseString();
            else if (k == "category") it.category = r.parseString();
            else if (k == "priceAtOrder") it.priceAtOrder = r.parseInt64();
            else if (k == "weight") it.weight = r.parseDouble();
            else if (k == "quantity") it.quantity = static_cast<int>(r.parseInt64());
            else throw std::runtime_error("Неизвестное поле в OrderItemData: " + k);
            r.tryConsume(',');
        }
        return it;
    }

    OrderData parseOrderDto(JsonReader& r) {
        OrderData od;
        r.expect('{');
        while (!r.tryConsume('}')) {
            std::string k = r.parseKey();
            if (k == "id") od.id = static_cast<int>(r.parseInt64());
            else if (k == "customer") od.customer = r.parseString();
            else if (k == "status") od.status = r.parseString();
            else if (k == "deliveryType") od.deliveryType = r.parseString();
            else if (k == "goodsPrice") od.goodsPrice = r.parseInt64();
            else if (k == "deliveryCost") od.deliveryCost = r.parseInt64();
            else if (k == "cashback") od.cashback = r.parseInt64();
            else if (k == "paidAmount") od.paidAmount = r.parseInt64();
            else if (k == "isPaid") od.isPaid = r.parseBool();
            else if (k == "hasGift") od.hasGift = r.parseBool();
            else if (k == "createdAt") od.createdAt = r.parseString();
            else if (k == "appliedDiscounts") {
                r.expect('[');
                while (!r.tryConsume(']')) {
                    od.appliedDiscounts.push_back(r.parseString());
                    r.tryConsume(',');
                }
            } else if (k == "items") {
                r.expect('[');
                while (!r.tryConsume(']')) {
                    od.items.push_back(parseOrderItemDto(r));
                    r.tryConsume(',');
                }
            } else {
                throw std::runtime_error("Неизвестное поле в OrderData: " + k);
            }
            r.tryConsume(',');
        }
        return od;
    }
}

std::string ShopMemento::serializeToJson() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(4);
    oss << "{\n";
    oss << "  \"nextProductId\": " << nextProductId_ << ",\n";
    oss << "  \"nextOrderId\": " << nextOrderId_ << ",\n";

    oss << "  \"shopSettings\": {\n"
        << "    \"maxActiveOrders\": " << shopSettings_.maxActiveOrders << ",\n"
        << "    \"warehouseLoadLimit\": " << shopSettings_.warehouseLoadLimit << ",\n"
    << "    \"backupWarehouseLimit\": " << shopSettings_.backupWarehouseLimit << ",\n"
    << "    \"defaultDeliveryType\": \"" << escapeJson(shopSettings_.defaultDeliveryType) << "\",\n"
    << "    \"region\": \"" << escapeJson(shopSettings_.region) << "\",\n"
    << "    \"vatRate\": " << shopSettings_.vatRate << "\n"
    << "  },\n";

oss << "  \"productsData\": [\n";
for (size_t i = 0; i < productsData_.size(); ++i) {
    const auto& p = productsData_[i];
    oss << "    {\"id\": " << p.id
        << ", \"type\": \"" << escapeJson(p.type) << "\""
        << ", \"name\": \"" << escapeJson(p.name) << "\""
        << ", \"category\": \"" << escapeJson(p.category) << "\""
        << ", \"price\": " << p.price
        << ", \"quantity\": " << p.quantity
        << ", \"weight\": " << p.weight
        << ", \"manufacturer\": \"" << escapeJson(p.manufacturer) << "\""
        << ", \"baseCharacteristics\": \"" << escapeJson(p.baseCharacteristics) << "\"}";
    if (i + 1 < productsData_.size()) oss << ",";
    oss << "\n";
}
oss << "  ],\n";

oss << "  \"warehouseStock\": [\n";
for (size_t i = 0; i < warehouseStock_.size(); ++i) {
    const auto& s = warehouseStock_[i];
    oss << "    {\"warehouseId\": \"" << escapeJson(s.warehouseId) << "\""
        << ", \"productId\": " << s.productId
        << ", \"quantity\": " << s.quantity << "}";
    if (i + 1 < warehouseStock_.size()) oss << ",";
    oss << "\n";
}
oss << "  ],\n";

oss << "  \"activeDiscounts\": [\n";
for (size_t i = 0; i < activeDiscounts_.size(); ++i) {
    const auto& d = activeDiscounts_[i];
    oss << "    {\"type\": \"" << escapeJson(d.type) << "\""
        << ", \"percent\": " << d.percent
        << ", \"cashbackRate\": " << d.cashbackRate
        << ", \"isActive\": " << (d.isActive ? "true" : "false")
        << ", \"validUntil\": \"" << escapeJson(d.validUntil) << "\"}";
    if (i + 1 < activeDiscounts_.size()) oss << ",";
    oss << "\n";
}
oss << "  ],\n";

oss << "  \"ordersData\": [\n";
for (size_t i = 0; i < ordersData_.size(); ++i) {
    const auto& o = ordersData_[i];
    oss << "    {\n"
        << "      \"id\": " << o.id << ",\n"
        << "      \"customer\": \"" << escapeJson(o.customer) << "\",\n"
        << "      \"status\": \"" << escapeJson(o.status) << "\",\n"
        << "      \"deliveryType\": \"" << escapeJson(o.deliveryType) << "\",\n"
        << "      \"goodsPrice\": " << o.goodsPrice << ",\n"
        << "      \"deliveryCost\": " << o.deliveryCost << ",\n"
        << "      \"cashback\": " << o.cashback << ",\n"
        << "      \"paidAmount\": " << o.paidAmount << ",\n"
        << "      \"isPaid\": " << (o.isPaid ? "true" : "false") << ",\n"
        << "      \"hasGift\": " << (o.hasGift ? "true" : "false") << ",\n"
        << "      \"createdAt\": \"" << escapeJson(o.createdAt) << "\",\n"
        << "      \"appliedDiscounts\": [";
    for (size_t j = 0; j < o.appliedDiscounts.size(); ++j) {
        oss << "\"" << escapeJson(o.appliedDiscounts[j]) << "\"";
        if (j + 1 < o.appliedDiscounts.size()) oss << ", ";
    }
    oss << "],\n      \"items\": [\n";
    for (size_t j = 0; j < o.items.size(); ++j) {
        const auto& it = o.items[j];
        oss << "        {\"productId\": " << it.productId
            << ", \"type\": \"" << escapeJson(it.type) << "\""
            << ", \"name\": \"" << escapeJson(it.name) << "\""
            << ", \"category\": \"" << escapeJson(it.category) << "\""
            << ", \"priceAtOrder\": " << it.priceAtOrder
            << ", \"weight\": " << it.weight
            << ", \"quantity\": " << it.quantity << "}";
        if (j + 1 < o.items.size()) oss << ",";
        oss << "\n";
    }
    oss << "      ]\n    }";
    if (i + 1 < ordersData_.size()) oss << ",";
    oss << "\n";
}
oss << "  ]\n";
oss << "}";
return oss.str();
}

ShopMemento ShopMemento::deserializeFromJson(const std::string& jsonStr, int version, const std::string& checksum) {
JsonReader r(jsonStr);
std::vector<ProductData> products;
std::vector<WarehouseStockData> stock;
std::vector<OrderData> orders;
std::vector<DiscountData> discounts;
ShopSettingsData settings;
int nextProdId = 1;
int nextOrdId = 1;

r.expect('{');
while (!r.tryConsume('}')) {
    std::string key = r.parseKey();
    if (key == "nextProductId") nextProdId = static_cast<int>(r.parseInt64());
    else if (key == "nextOrderId") nextOrdId = static_cast<int>(r.parseInt64());
    else if (key == "shopSettings") settings = parseSettingsDto(r);
    else if (key == "productsData") {
        r.expect('[');
        while (!r.tryConsume(']')) {
            products.push_back(parseProductDto(r));
            r.tryConsume(',');
        }
    } else if (key == "warehouseStock") {
        r.expect('[');
        while (!r.tryConsume(']')) {
            stock.push_back(parseStockDto(r));
            r.tryConsume(',');
        }
    } else if (key == "activeDiscounts") {
        r.expect('[');
        while (!r.tryConsume(']')) {
            discounts.push_back(parseDiscountDto(r));
            r.tryConsume(',');
        }
    } else if (key == "ordersData") {
        r.expect('[');
        while (!r.tryConsume(']')) {
            orders.push_back(parseOrderDto(r));
            r.tryConsume(',');
        }
    } else {
        throw std::runtime_error("Неизвестное корневое поле JSON: " + key);
    }
    r.tryConsume(',');
}
r.ensureEnd();

return ShopMemento(std::move(products), std::move(stock), std::move(orders),
                   std::move(discounts), std::move(settings), nextProdId, nextOrdId, version, checksum);
}
