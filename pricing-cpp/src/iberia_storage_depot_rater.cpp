// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageDepotRater::IberiaStorageDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage depot");
    }
}

double IberiaStorageDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageDepotRater::baseRate(const IberiaStorageDepotInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_DEPOT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaStorageDepotRater::validate(const IberiaStorageDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaStorageDepotRater::rateDiscountByAge(const IberiaStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_DEPOT.DISCOUNTBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageDepotRater::rateDiscountForTerm(const IberiaStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_DEPOT.DISCOUNTFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageDepotRater::rateCommissionByAge(const IberiaStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_DEPOT.COMMISSIONBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageDepotRater::rateLevyForPeril(const IberiaStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_DEPOT.LEVYFORPERIL", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
