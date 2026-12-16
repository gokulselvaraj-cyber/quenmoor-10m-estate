// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStoragePerilRater::NordicStoragePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage peril");
    }
}

double NordicStoragePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStoragePerilRater::baseRate(const NordicStoragePerilInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_PERIL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicStoragePerilRater::validate(const NordicStoragePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicStoragePerilRater::rateLoadingForPeril(const NordicStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PERIL.LOADINGFORPERIL", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePerilRater::rateReserve(const NordicStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PERIL.RESERVE", 1.10);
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

double NordicStoragePerilRater::rateCommission(const NordicStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PERIL.COMMISSION", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePerilRater::rateReserveForTerm(const NordicStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PERIL.RESERVEFORTERM", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePerilRater::rateDiscountByClass(const NordicStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PERIL.DISCOUNTBYCLASS", 1.00);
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

double NordicStoragePerilRater::rateBrokerage(const NordicStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PERIL.BROKERAGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePerilRater::rateSurchargeByAge(const NordicStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PERIL.SURCHARGEBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePerilRater::rateSurchargeByRoute(const NordicStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PERIL.SURCHARGEBYROUTE", 1.25);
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

double NordicStoragePerilRater::rateBrokerageForTerm(const NordicStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PERIL.BROKERAGEFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStoragePerilRater::rateLevyByRoute(const NordicStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_PERIL.LEVYBYROUTE", 0.85);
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

}  // namespace qnm::pricing
