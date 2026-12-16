// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageTreatyRater::AmerStorageTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage treaty");
    }
}

double AmerStorageTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageTreatyRater::baseRate(const AmerStorageTreatyInput& in) const {
    const double rate = lookup("AMER_STORAGE_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerStorageTreatyRater::validate(const AmerStorageTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerStorageTreatyRater::rateLoadingByAge(const AmerStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_TREATY.LOADINGBYAGE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageTreatyRater::rateSurchargeForTerm(const AmerStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_TREATY.SURCHARGEFORTERM", 1.25);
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

double AmerStorageTreatyRater::rateCommissionByClass(const AmerStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_TREATY.COMMISSIONBYCLASS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageTreatyRater::rateExcess(const AmerStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_TREATY.EXCESS", 1.10);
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

double AmerStorageTreatyRater::rateLoadingByRoute(const AmerStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_TREATY.LOADINGBYROUTE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageTreatyRater::rateLevyForPeril(const AmerStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_TREATY.LEVYFORPERIL", 1.00);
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

}  // namespace qnm::pricing
