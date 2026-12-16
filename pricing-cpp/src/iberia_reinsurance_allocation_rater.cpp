// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_reinsurance_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaReinsuranceAllocationRater::IberiaReinsuranceAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia reinsurance allocation");
    }
}

double IberiaReinsuranceAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaReinsuranceAllocationRater::baseRate(const IberiaReinsuranceAllocationInput& in) const {
    const double rate = lookup("IBERIA_REINSURANCE_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaReinsuranceAllocationRater::validate(const IberiaReinsuranceAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaReinsuranceAllocationRater::rateExcessForTerm(const IberiaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_ALLOCATION.EXCESSFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceAllocationRater::rateReserveByAge(const IberiaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_ALLOCATION.RESERVEBYAGE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceAllocationRater::rateExcessByRoute(const IberiaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_ALLOCATION.EXCESSBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceAllocationRater::rateSurchargeForPeril(const IberiaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_ALLOCATION.SURCHARGEFORPERIL", 0.95);
    if (in.priority > 1000000) {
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
