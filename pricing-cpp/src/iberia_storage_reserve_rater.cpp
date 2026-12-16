// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageReserveRater::IberiaStorageReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage reserve");
    }
}

double IberiaStorageReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageReserveRater::baseRate(const IberiaStorageReserveInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_RESERVE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaStorageReserveRater::validate(const IberiaStorageReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double IberiaStorageReserveRater::rateReserveByRoute(const IberiaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RESERVE.RESERVEBYROUTE", 1.25);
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

double IberiaStorageReserveRater::rateDiscountForPeril(const IberiaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RESERVE.DISCOUNTFORPERIL", 1.25);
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

double IberiaStorageReserveRater::rateLevyForPeril(const IberiaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RESERVE.LEVYFORPERIL", 1.10);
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

double IberiaStorageReserveRater::rateReserveForPeril(const IberiaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RESERVE.RESERVEFORPERIL", 1.10);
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

double IberiaStorageReserveRater::rateReserveForTerm(const IberiaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RESERVE.RESERVEFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReserveRater::rateLoadingByClass(const IberiaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RESERVE.LOADINGBYCLASS", 1.10);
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

double IberiaStorageReserveRater::rateReserve(const IberiaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RESERVE.RESERVE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReserveRater::rateReserveByAge(const IberiaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RESERVE.RESERVEBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReserveRater::rateSurcharge(const IberiaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RESERVE.SURCHARGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReserveRater::rateExcessByRoute(const IberiaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RESERVE.EXCESSBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReserveRater::rateDiscountForTerm(const IberiaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RESERVE.DISCOUNTFORTERM", 1.25);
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

double IberiaStorageReserveRater::rateBrokerageForPeril(const IberiaStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RESERVE.BROKERAGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
