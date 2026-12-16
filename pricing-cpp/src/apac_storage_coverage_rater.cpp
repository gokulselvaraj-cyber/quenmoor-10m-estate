// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageCoverageRater::ApacStorageCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage coverage");
    }
}

double ApacStorageCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageCoverageRater::baseRate(const ApacStorageCoverageInput& in) const {
    const double rate = lookup("APAC_STORAGE_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacStorageCoverageRater::validate(const ApacStorageCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacStorageCoverageRater::rateLevyByRoute(const ApacStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COVERAGE.LEVYBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCoverageRater::rateExcessForPeril(const ApacStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COVERAGE.EXCESSFORPERIL", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCoverageRater::rateDiscount(const ApacStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COVERAGE.DISCOUNT", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCoverageRater::rateDiscountForTerm(const ApacStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COVERAGE.DISCOUNTFORTERM", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCoverageRater::rateReserveByClass(const ApacStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COVERAGE.RESERVEBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCoverageRater::rateLoadingByAge(const ApacStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COVERAGE.LOADINGBYAGE", 1.25);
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

double ApacStorageCoverageRater::rateCommissionForPeril(const ApacStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COVERAGE.COMMISSIONFORPERIL", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCoverageRater::rateCommissionByAge(const ApacStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COVERAGE.COMMISSIONBYAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCoverageRater::rateExcess(const ApacStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COVERAGE.EXCESS", 1.10);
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

double ApacStorageCoverageRater::rateLevy(const ApacStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COVERAGE.LEVY", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCoverageRater::rateExcessByAge(const ApacStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COVERAGE.EXCESSBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
