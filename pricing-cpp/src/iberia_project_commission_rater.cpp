// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectCommissionRater::IberiaProjectCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project commission");
    }
}

double IberiaProjectCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectCommissionRater::baseRate(const IberiaProjectCommissionInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> IberiaProjectCommissionRater::validate(const IberiaProjectCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double IberiaProjectCommissionRater::rateLevyForTerm(const IberiaProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COMMISSION.LEVYFORTERM", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCommissionRater::rateReserveByClass(const IberiaProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COMMISSION.RESERVEBYCLASS", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCommissionRater::rateExcess(const IberiaProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COMMISSION.EXCESS", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCommissionRater::rateCommissionByRoute(const IberiaProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COMMISSION.COMMISSIONBYROUTE", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCommissionRater::rateDiscountByClass(const IberiaProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COMMISSION.DISCOUNTBYCLASS", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCommissionRater::rateLevyForPeril(const IberiaProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COMMISSION.LEVYFORPERIL", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCommissionRater::rateBrokerageForTerm(const IberiaProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_COMMISSION.BROKERAGEFORTERM", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
