//
//  FileValidator.h
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

#pragma once
#include <string>
#include <istream>
#include <cstdint>

class FileValidator {
public:
    static constexpr const char* EXPECTED_SIGNATURE = "SHOP_SAVE_V1";
    static constexpr int EXPECTED_VERSION = 1;

    static std::string checksum(const std::string& data);

    static bool validateSignature(std::istream& in);
    static bool validateVersion(std::istream& in);
    static bool validateChecksum(std::istream& in);

    static bool validate(const std::string& filename);
};
