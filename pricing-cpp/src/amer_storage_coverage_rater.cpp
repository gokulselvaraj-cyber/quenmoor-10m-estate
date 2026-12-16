// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageCoverageRater::AmerStorageCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage coverage");
    }
}

double AmerStorageCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageCoverageRater::baseRate(const AmerStorageCoverageInput& in) const {
    const double rate = lookup("AMER_STORAGE_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerStorageCoverageRater::validate(const AmerStorageCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerStorageCoverageRater::rateLevyForTerm(const AmerStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COVERAGE.LEVYFORTERM", 0.95);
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

double AmerStorageCoverageRater::rateDiscountForPeril(const AmerStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COVERAGE.DISCOUNTFORPERIL", 0.95);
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

double AmerStorageCoverageRater::rateLevyForPeril(const AmerStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COVERAGE.LEVYFORPERIL", 1.00);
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

double AmerStorageCoverageRater::rateSurchargeByAge(const AmerStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COVERAGE.SURCHARGEBYAGE", 1.10);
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

double AmerStorageCoverageRater::rateLoadingByAge(const AmerStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COVERAGE.LOADINGBYAGE", 1.25);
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

double AmerStorageCoverageRater::rateBrokerageByClass(const AmerStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COVERAGE.BROKERAGEBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCoverageRater::rateReserveByRoute(const AmerStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COVERAGE.RESERVEBYROUTE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCoverageRater::rateLevy(const AmerStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COVERAGE.LEVY", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCoverageRater::rateExcessForTerm(const AmerStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COVERAGE.EXCESSFORTERM", 0.85);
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

double AmerStorageCoverageRater::rateLoadingByClass(const AmerStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COVERAGE.LOADINGBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
