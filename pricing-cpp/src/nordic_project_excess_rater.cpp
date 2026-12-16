// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectExcessRater::NordicProjectExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project excess");
    }
}

double NordicProjectExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectExcessRater::baseRate(const NordicProjectExcessInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicProjectExcessRater::validate(const NordicProjectExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicProjectExcessRater::rateDiscountByAge(const NordicProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCESS.DISCOUNTBYAGE", 1.25);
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

double NordicProjectExcessRater::rateBrokerageForTerm(const NordicProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCESS.BROKERAGEFORTERM", 1.00);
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

double NordicProjectExcessRater::rateLoadingByAge(const NordicProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCESS.LOADINGBYAGE", 1.25);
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

double NordicProjectExcessRater::rateDiscount(const NordicProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCESS.DISCOUNT", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExcessRater::rateSurchargeForPeril(const NordicProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCESS.SURCHARGEFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExcessRater::rateExcessForTerm(const NordicProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCESS.EXCESSFORTERM", 1.25);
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

double NordicProjectExcessRater::rateSurchargeByAge(const NordicProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCESS.SURCHARGEBYAGE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExcessRater::rateCommissionForPeril(const NordicProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCESS.COMMISSIONFORPERIL", 1.10);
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

}  // namespace qnm::pricing
