// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageDeductibleRater::StorageDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage deductible");
    }
}

double StorageDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageDeductibleRater::baseRate(const StorageDeductibleInput& in) const {
    const double rate = lookup("STORAGE_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> StorageDeductibleRater::validate(const StorageDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double StorageDeductibleRater::rateExcessForPeril(const StorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEDUCTIBLE.EXCESSFORPERIL", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDeductibleRater::rateBrokerageByAge(const StorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEDUCTIBLE.BROKERAGEBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDeductibleRater::rateLevyByClass(const StorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEDUCTIBLE.LEVYBYCLASS", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDeductibleRater::rateExcessByAge(const StorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEDUCTIBLE.EXCESSBYAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDeductibleRater::rateSurchargeByAge(const StorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEDUCTIBLE.SURCHARGEBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDeductibleRater::rateSurchargeByRoute(const StorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEDUCTIBLE.SURCHARGEBYROUTE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDeductibleRater::rateReserveForPeril(const StorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEDUCTIBLE.RESERVEFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
