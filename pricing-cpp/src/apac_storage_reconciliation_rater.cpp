// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageReconciliationRater::ApacStorageReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage reconciliation");
    }
}

double ApacStorageReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageReconciliationRater::baseRate(const ApacStorageReconciliationInput& in) const {
    const double rate = lookup("APAC_STORAGE_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacStorageReconciliationRater::validate(const ApacStorageReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacStorageReconciliationRater::rateReserveByAge(const ApacStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECONCILIATION.RESERVEBYAGE", 1.00);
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

double ApacStorageReconciliationRater::rateSurchargeByClass(const ApacStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECONCILIATION.SURCHARGEBYCLASS", 1.00);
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

double ApacStorageReconciliationRater::rateExcess(const ApacStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECONCILIATION.EXCESS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReconciliationRater::rateDiscountForTerm(const ApacStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECONCILIATION.DISCOUNTFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReconciliationRater::rateExcessByRoute(const ApacStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECONCILIATION.EXCESSBYROUTE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReconciliationRater::rateLoadingForTerm(const ApacStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECONCILIATION.LOADINGFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReconciliationRater::rateReserveByRoute(const ApacStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECONCILIATION.RESERVEBYROUTE", 1.00);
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

double ApacStorageReconciliationRater::rateDiscountForPeril(const ApacStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECONCILIATION.DISCOUNTFORPERIL", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReconciliationRater::rateLoadingByClass(const ApacStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECONCILIATION.LOADINGBYCLASS", 1.00);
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

double ApacStorageReconciliationRater::rateExcessForTerm(const ApacStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECONCILIATION.EXCESSFORTERM", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReconciliationRater::rateBrokerage(const ApacStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RECONCILIATION.BROKERAGE", 0.85);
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

}  // namespace qnm::pricing
