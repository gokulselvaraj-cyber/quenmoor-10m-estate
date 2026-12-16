// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineDeductibleRater::IberiaMarineDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine deductible");
    }
}

double IberiaMarineDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineDeductibleRater::baseRate(const IberiaMarineDeductibleInput& in) const {
    const double rate = lookup("IBERIA_MARINE_DEDUCTIBLE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaMarineDeductibleRater::validate(const IberiaMarineDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double IberiaMarineDeductibleRater::rateBrokerageForPeril(const IberiaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEDUCTIBLE.BROKERAGEFORPERIL", 1.00);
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

double IberiaMarineDeductibleRater::rateCommissionByRoute(const IberiaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEDUCTIBLE.COMMISSIONBYROUTE", 1.10);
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

double IberiaMarineDeductibleRater::rateDiscountByClass(const IberiaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEDUCTIBLE.DISCOUNTBYCLASS", 1.00);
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

double IberiaMarineDeductibleRater::rateSurchargeForPeril(const IberiaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEDUCTIBLE.SURCHARGEFORPERIL", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineDeductibleRater::rateCommissionForPeril(const IberiaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEDUCTIBLE.COMMISSIONFORPERIL", 1.10);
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

}  // namespace qnm::pricing
