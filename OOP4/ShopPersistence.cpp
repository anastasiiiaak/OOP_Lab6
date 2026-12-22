//
//  ShopPersistence.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//
#include "ShopPersistence.h"
#include "StateSerializer.h"
#include "FileValidator.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

void ShopSaver::save(const OrderMediator& mediator, const std::string& filename) const {
    if (filename.empty()) {
        throw std::invalid_argument("Имя файла для сохранения не может быть пустым");
    }

    ShopMemento memento = StateSerializer::createMemento(mediator);
    std::string payload = memento.serializeToJson();
    std::string crc = FileValidator::checksum(payload);
    memento.setChecksum(crc);

    std::ofstream outFile(filename, std::ios::binary | std::ios::trunc);
    if (!outFile.is_open()) {
        throw std::runtime_error("Не удалось открыть файл для записи: " + filename);
    }

    outFile << FileValidator::EXPECTED_SIGNATURE << "\n"
            << "VERSION:" << memento.getVersion() << "\n"
            << "CHECKSUM:" << crc << "\n"
            << "---PAYLOAD---\n"
            << payload;

    outFile.flush();
    if (outFile.fail()) {
        throw std::runtime_error("Ошибка записи в файл: " + filename);
    }
}

ShopMemento ShopLoader::load(const std::string& filename) const {
    if (filename.empty()) {
        throw std::invalid_argument("Имя файла для загрузки не может быть пустым");
    }

    if (!FileValidator::validate(filename)) {
        throw std::runtime_error("Ошибка валидации файла '" + filename +
                                 "': неверная сигнатура, версия или контрольная сумма CRC32");
    }

    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile.is_open()) {
        throw std::runtime_error("Не удалось открыть файл для чтения: " + filename);
    }

    std::string sigLine, verLine, csLine, sepLine;
    std::getline(inFile, sigLine);
    std::getline(inFile, verLine);
    std::getline(inFile, csLine);
    std::getline(inFile, sepLine);

    if (!verLine.empty() && verLine.back() == '\r') verLine.pop_back();
    if (!csLine.empty() && csLine.back() == '\r') csLine.pop_back();

    int version = std::stoi(verLine.substr(8));
    std::string expectedCrc = csLine.substr(9);

    std::ostringstream payloadStream;
    payloadStream << inFile.rdbuf();
    if (inFile.bad()) {
        throw std::runtime_error("Ошибка чтения данных из файла: " + filename);
    }

    return ShopMemento::deserializeFromJson(payloadStream.str(), version, expectedCrc);
}
