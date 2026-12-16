// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStoragePortRater::NordicStoragePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage port");
    }
}

double NordicStoragePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStoragePortRater::baseRate(const NordicStoragePortInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicStoragePortRater::validate(const NordicStoragePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double NordicStoragePortRater::rateSurchargeByRoute(const NordicStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PORT.SURCHARGEBYROUTE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePortRater::rateExcessForPeril(const NordicStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PORT.EXCESSFORPERIL", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePortRater::rateBrokerageForTerm(const NordicStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PORT.BROKERAGEFORTERM", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePortRater::rateReserveByClass(const NordicStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PORT.RESERVEBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePortRater::rateBrokerageForPeril(const NordicStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PORT.BROKERAGEFORPERIL", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePortRater::rateExcess(const NordicStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PORT.EXCESS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePortRater::rateSurchargeByClass(const NordicStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PORT.SURCHARGEBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePortRater::rateReserveForTerm(const NordicStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PORT.RESERVEFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePortRater::rateReserve(const NordicStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PORT.RESERVE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePortRater::rateLevyForTerm(const NordicStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PORT.LEVYFORTERM", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePortRater::rateExcessByRoute(const NordicStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PORT.EXCESSBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
