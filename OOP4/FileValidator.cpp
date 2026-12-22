//
//  FileValidator.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

#include "FileValidator.h"
#include <fstream>
#include <sstream>
#include <iomanip>

namespace {
    void stripCR(std::string& s) {
        if (!s.empty() && s.back() == '\r') s.pop_back();
    }
}

std::string FileValidator::checksum(const std::string& data) {
    std::uint32_t crc = 0xFFFFFFFFu;
    for (unsigned char byte : data) {
        crc ^= byte;
        for (int k = 0; k < 8; ++k) {
            crc = (crc & 1u) ? ((crc >> 1) ^ 0xEDB88320u) : (crc >> 1);
        }
    }
    crc ^= 0xFFFFFFFFu;

    std::ostringstream oss;
    oss << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << crc;
    return oss.str();
}

bool FileValidator::validateSignature(std::istream& in) {
    std::string line;
    if (!std::getline(in, line)) return false;
    stripCR(line);
    return line == EXPECTED_SIGNATURE;
}

bool FileValidator::validateVersion(std::istream& in) {
    std::string line;
    if (!std::getline(in, line)) return false;
    stripCR(line);
    if (line.rfind("VERSION:", 0) != 0) return false;
    try {
        size_t pos = 0;
        std::string numStr = line.substr(8);
        int ver = std::stoi(numStr, &pos);
        return pos == numStr.size() && ver == EXPECTED_VERSION;
    } catch (...) {
        return false;
    }
}

bool FileValidator::validateChecksum(std::istream& in) {
    std::string csLine, sepLine;
    if (!std::getline(in, csLine)) return false;
    if (!std::getline(in, sepLine)) return false;
    stripCR(csLine);
    stripCR(sepLine);

    if (csLine.rfind("CHECKSUM:", 0) != 0) return false;
    if (sepLine != "---PAYLOAD---") return false;

    std::string expectedHex = csLine.substr(9);
    if (expectedHex.size() != 8) return false;

    std::ostringstream payloadStream;
    payloadStream << in.rdbuf();
    if (in.bad()) return false;

    std::string payload = payloadStream.str();
    if (payload.empty()) return false;

    return checksum(payload) == expectedHex;
}

bool FileValidator::validate(const std::string& filename) {
    // RAII: std::ifstream автоматически закрывается при выходе из области видимости
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile.is_open()) return false;
    return validateSignature(inFile) && validateVersion(inFile) && validateChecksum(inFile);
}
