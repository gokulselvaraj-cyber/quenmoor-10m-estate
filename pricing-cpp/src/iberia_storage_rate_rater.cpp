// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageRateRater::IberiaStorageRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage rate");
    }
}

double IberiaStorageRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageRateRater::baseRate(const IberiaStorageRateInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_RATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaStorageRateRater::validate(const IberiaStorageRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaStorageRateRater::rateLevyForPeril(const IberiaStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RATE.LEVYFORPERIL", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRateRater::rateCommissionByRoute(const IberiaStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RATE.COMMISSIONBYROUTE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRateRater::rateSurchargeByClass(const IberiaStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RATE.SURCHARGEBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRateRater::rateReserveForPeril(const IberiaStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RATE.RESERVEFORPERIL", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRateRater::rateExcessForTerm(const IberiaStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RATE.EXCESSFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRateRater::rateCommissionForTerm(const IberiaStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RATE.COMMISSIONFORTERM", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRateRater::rateLoadingByAge(const IberiaStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RATE.LOADINGBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRateRater::rateCommissionByClass(const IberiaStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RATE.COMMISSIONBYCLASS", 1.25);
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

}  // namespace qnm::pricing
