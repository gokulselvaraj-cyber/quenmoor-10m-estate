// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceAllocationRater::AmerReinsuranceAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance allocation");
    }
}

double AmerReinsuranceAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceAllocationRater::baseRate(const AmerReinsuranceAllocationInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerReinsuranceAllocationRater::validate(const AmerReinsuranceAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerReinsuranceAllocationRater::rateCommissionByAge(const AmerReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ALLOCATION.COMMISSIONBYAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceAllocationRater::rateSurcharge(const AmerReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ALLOCATION.SURCHARGE", 1.10);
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

double AmerReinsuranceAllocationRater::rateCommission(const AmerReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ALLOCATION.COMMISSION", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceAllocationRater::rateBrokerageByRoute(const AmerReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ALLOCATION.BROKERAGEBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceAllocationRater::rateReserveByClass(const AmerReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ALLOCATION.RESERVEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
