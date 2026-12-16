// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageCommissionRater::NordicStorageCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage commission");
    }
}

double NordicStorageCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageCommissionRater::baseRate(const NordicStorageCommissionInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicStorageCommissionRater::validate(const NordicStorageCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicStorageCommissionRater::rateLevyForPeril(const NordicStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COMMISSION.LEVYFORPERIL", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCommissionRater::rateLevy(const NordicStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COMMISSION.LEVY", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCommissionRater::rateExcess(const NordicStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COMMISSION.EXCESS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCommissionRater::rateLevyByAge(const NordicStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COMMISSION.LEVYBYAGE", 1.25);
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

double NordicStorageCommissionRater::rateDiscountByRoute(const NordicStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COMMISSION.DISCOUNTBYROUTE", 0.95);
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

double NordicStorageCommissionRater::rateLevyForTerm(const NordicStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COMMISSION.LEVYFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCommissionRater::rateDiscountByAge(const NordicStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COMMISSION.DISCOUNTBYAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCommissionRater::rateBrokerageByRoute(const NordicStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COMMISSION.BROKERAGEBYROUTE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCommissionRater::rateExcessForTerm(const NordicStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COMMISSION.EXCESSFORTERM", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCommissionRater::rateLoadingByClass(const NordicStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COMMISSION.LOADINGBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
