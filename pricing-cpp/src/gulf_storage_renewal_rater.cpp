// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageRenewalRater::GulfStorageRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage renewal");
    }
}

double GulfStorageRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageRenewalRater::baseRate(const GulfStorageRenewalInput& in) const {
    const double rate = lookup("GULF_STORAGE_RENEWAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfStorageRenewalRater::validate(const GulfStorageRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double GulfStorageRenewalRater::rateBrokerageForPeril(const GulfStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RENEWAL.BROKERAGEFORPERIL", 1.00);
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

double GulfStorageRenewalRater::rateBrokerageByRoute(const GulfStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RENEWAL.BROKERAGEBYROUTE", 0.85);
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

double GulfStorageRenewalRater::rateCommissionForTerm(const GulfStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RENEWAL.COMMISSIONFORTERM", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRenewalRater::rateSurchargeForPeril(const GulfStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RENEWAL.SURCHARGEFORPERIL", 1.25);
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

double GulfStorageRenewalRater::rateLoading(const GulfStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RENEWAL.LOADING", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRenewalRater::rateLevyForTerm(const GulfStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RENEWAL.LEVYFORTERM", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageRenewalRater::rateCommissionForPeril(const GulfStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RENEWAL.COMMISSIONFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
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
