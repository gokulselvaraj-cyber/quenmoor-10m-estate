// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageDepotRater::StorageDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage depot");
    }
}

double StorageDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageDepotRater::baseRate(const StorageDepotInput& in) const {
    const double rate = lookup("STORAGE_DEPOT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> StorageDepotRater::validate(const StorageDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double StorageDepotRater::rateReserveForTerm(const StorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEPOT.RESERVEFORTERM", 1.25);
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

double StorageDepotRater::rateLevy(const StorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEPOT.LEVY", 0.95);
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

double StorageDepotRater::rateCommissionByClass(const StorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEPOT.COMMISSIONBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDepotRater::rateCommissionByAge(const StorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEPOT.COMMISSIONBYAGE", 1.25);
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

double StorageDepotRater::rateBrokerageForPeril(const StorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEPOT.BROKERAGEFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDepotRater::rateExcess(const StorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEPOT.EXCESS", 0.85);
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

double StorageDepotRater::rateBrokerageByClass(const StorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEPOT.BROKERAGEBYCLASS", 1.10);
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

double StorageDepotRater::rateSurchargeByClass(const StorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DEPOT.SURCHARGEBYCLASS", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
