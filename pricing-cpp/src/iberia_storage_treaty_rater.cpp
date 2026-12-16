// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageTreatyRater::IberiaStorageTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage treaty");
    }
}

double IberiaStorageTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageTreatyRater::baseRate(const IberiaStorageTreatyInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaStorageTreatyRater::validate(const IberiaStorageTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaStorageTreatyRater::rateSurcharge(const IberiaStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_TREATY.SURCHARGE", 0.85);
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

double IberiaStorageTreatyRater::rateLoadingByClass(const IberiaStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_TREATY.LOADINGBYCLASS", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageTreatyRater::rateReserveForPeril(const IberiaStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_TREATY.RESERVEFORPERIL", 0.95);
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

double IberiaStorageTreatyRater::rateLevy(const IberiaStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_TREATY.LEVY", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageTreatyRater::rateExcess(const IberiaStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_TREATY.EXCESS", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
