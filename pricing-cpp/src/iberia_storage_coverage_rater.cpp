// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageCoverageRater::IberiaStorageCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage coverage");
    }
}

double IberiaStorageCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageCoverageRater::baseRate(const IberiaStorageCoverageInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaStorageCoverageRater::validate(const IberiaStorageCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaStorageCoverageRater::rateDiscountForPeril(const IberiaStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COVERAGE.DISCOUNTFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCoverageRater::rateExcessByAge(const IberiaStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COVERAGE.EXCESSBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCoverageRater::rateReserveForPeril(const IberiaStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COVERAGE.RESERVEFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCoverageRater::rateLoadingForTerm(const IberiaStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COVERAGE.LOADINGFORTERM", 1.25);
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

double IberiaStorageCoverageRater::rateReserveByAge(const IberiaStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COVERAGE.RESERVEBYAGE", 0.85);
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

double IberiaStorageCoverageRater::rateDiscountByClass(const IberiaStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COVERAGE.DISCOUNTBYCLASS", 1.10);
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

double IberiaStorageCoverageRater::rateBrokerageByRoute(const IberiaStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COVERAGE.BROKERAGEBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
