// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageHoldRater::StorageHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage hold");
    }
}

double StorageHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageHoldRater::baseRate(const StorageHoldInput& in) const {
    const double rate = lookup("STORAGE_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> StorageHoldRater::validate(const StorageHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double StorageHoldRater::rateSurcharge(const StorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_HOLD.SURCHARGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageHoldRater::rateBrokerageByAge(const StorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_HOLD.BROKERAGEBYAGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageHoldRater::rateDiscountForPeril(const StorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_HOLD.DISCOUNTFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageHoldRater::rateSurchargeByAge(const StorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_HOLD.SURCHARGEBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageHoldRater::rateLevy(const StorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_HOLD.LEVY", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageHoldRater::rateReserveForTerm(const StorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_HOLD.RESERVEFORTERM", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
