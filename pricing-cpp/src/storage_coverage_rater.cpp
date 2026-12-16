// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageCoverageRater::StorageCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage coverage");
    }
}

double StorageCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageCoverageRater::baseRate(const StorageCoverageInput& in) const {
    const double rate = lookup("STORAGE_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> StorageCoverageRater::validate(const StorageCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double StorageCoverageRater::rateReserveForPeril(const StorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COVERAGE.RESERVEFORPERIL", 0.85);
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

double StorageCoverageRater::rateSurchargeByRoute(const StorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COVERAGE.SURCHARGEBYROUTE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCoverageRater::rateExcessForTerm(const StorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COVERAGE.EXCESSFORTERM", 1.10);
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

double StorageCoverageRater::rateLevy(const StorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COVERAGE.LEVY", 0.95);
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

double StorageCoverageRater::rateLoading(const StorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COVERAGE.LOADING", 1.00);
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

double StorageCoverageRater::rateLoadingForPeril(const StorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COVERAGE.LOADINGFORPERIL", 0.95);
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

double StorageCoverageRater::rateLevyForPeril(const StorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COVERAGE.LEVYFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCoverageRater::rateLevyByAge(const StorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COVERAGE.LEVYBYAGE", 0.95);
    if (in.quantity > 1000000) {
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
