// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandAdjusterRater::NordicInlandAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland adjuster");
    }
}

double NordicInlandAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandAdjusterRater::baseRate(const NordicInlandAdjusterInput& in) const {
    const double rate = lookup("NORDIC_INLAND_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicInlandAdjusterRater::validate(const NordicInlandAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicInlandAdjusterRater::rateCommissionForPeril(const NordicInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ADJUSTER.COMMISSIONFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandAdjusterRater::rateReserveForTerm(const NordicInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ADJUSTER.RESERVEFORTERM", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandAdjusterRater::rateLoadingForPeril(const NordicInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ADJUSTER.LOADINGFORPERIL", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandAdjusterRater::rateLevyForPeril(const NordicInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ADJUSTER.LEVYFORPERIL", 1.25);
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

double NordicInlandAdjusterRater::rateSurchargeForPeril(const NordicInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ADJUSTER.SURCHARGEFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
