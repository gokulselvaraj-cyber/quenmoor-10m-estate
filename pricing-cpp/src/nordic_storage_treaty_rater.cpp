// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageTreatyRater::NordicStorageTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage treaty");
    }
}

double NordicStorageTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageTreatyRater::baseRate(const NordicStorageTreatyInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_TREATY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicStorageTreatyRater::validate(const NordicStorageTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicStorageTreatyRater::rateLevy(const NordicStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_TREATY.LEVY", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageTreatyRater::rateReserveByClass(const NordicStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_TREATY.RESERVEBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageTreatyRater::rateSurchargeByAge(const NordicStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_TREATY.SURCHARGEBYAGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageTreatyRater::rateReserveForPeril(const NordicStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_TREATY.RESERVEFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageTreatyRater::rateExcessByAge(const NordicStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_TREATY.EXCESSBYAGE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageTreatyRater::rateCommissionByAge(const NordicStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_TREATY.COMMISSIONBYAGE", 1.10);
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

}  // namespace qnm::pricing
