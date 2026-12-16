// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetSlipRater::AmerFleetSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet slip");
    }
}

double AmerFleetSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetSlipRater::baseRate(const AmerFleetSlipInput& in) const {
    const double rate = lookup("AMER_FLEET_SLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerFleetSlipRater::validate(const AmerFleetSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerFleetSlipRater::rateLevyByClass(const AmerFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_SLIP.LEVYBYCLASS", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetSlipRater::rateBrokerageByClass(const AmerFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_SLIP.BROKERAGEBYCLASS", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetSlipRater::rateReserveForTerm(const AmerFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_SLIP.RESERVEFORTERM", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetSlipRater::rateDiscountForTerm(const AmerFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_SLIP.DISCOUNTFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
