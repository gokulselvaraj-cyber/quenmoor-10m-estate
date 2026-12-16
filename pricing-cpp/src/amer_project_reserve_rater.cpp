// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectReserveRater::AmerProjectReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project reserve");
    }
}

double AmerProjectReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectReserveRater::baseRate(const AmerProjectReserveInput& in) const {
    const double rate = lookup("AMER_PROJECT_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerProjectReserveRater::validate(const AmerProjectReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerProjectReserveRater::rateLoadingByClass(const AmerProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RESERVE.LOADINGBYCLASS", 0.85);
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

double AmerProjectReserveRater::rateExcessByClass(const AmerProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RESERVE.EXCESSBYCLASS", 0.95);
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

double AmerProjectReserveRater::rateDiscountByRoute(const AmerProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RESERVE.DISCOUNTBYROUTE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReserveRater::rateExcess(const AmerProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RESERVE.EXCESS", 0.95);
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

double AmerProjectReserveRater::rateReserveForPeril(const AmerProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RESERVE.RESERVEFORPERIL", 0.85);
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

double AmerProjectReserveRater::rateLoadingForPeril(const AmerProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RESERVE.LOADINGFORPERIL", 1.10);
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

double AmerProjectReserveRater::rateExcessForPeril(const AmerProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RESERVE.EXCESSFORPERIL", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectReserveRater::rateReserveByClass(const AmerProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RESERVE.RESERVEBYCLASS", 1.10);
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

double AmerProjectReserveRater::rateCommissionByRoute(const AmerProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RESERVE.COMMISSIONBYROUTE", 1.25);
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

}  // namespace qnm::pricing
