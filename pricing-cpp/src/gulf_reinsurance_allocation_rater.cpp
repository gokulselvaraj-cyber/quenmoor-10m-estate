// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceAllocationRater::GulfReinsuranceAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance allocation");
    }
}

double GulfReinsuranceAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceAllocationRater::baseRate(const GulfReinsuranceAllocationInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfReinsuranceAllocationRater::validate(const GulfReinsuranceAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double GulfReinsuranceAllocationRater::rateCommission(const GulfReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ALLOCATION.COMMISSION", 1.25);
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

double GulfReinsuranceAllocationRater::rateSurchargeForTerm(const GulfReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ALLOCATION.SURCHARGEFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceAllocationRater::rateCommissionByClass(const GulfReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ALLOCATION.COMMISSIONBYCLASS", 1.10);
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

double GulfReinsuranceAllocationRater::rateSurchargeByRoute(const GulfReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ALLOCATION.SURCHARGEBYROUTE", 1.10);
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

double GulfReinsuranceAllocationRater::rateLevyByClass(const GulfReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ALLOCATION.LEVYBYCLASS", 0.95);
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

double GulfReinsuranceAllocationRater::rateDiscountByAge(const GulfReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ALLOCATION.DISCOUNTBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceAllocationRater::rateReserveForTerm(const GulfReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ALLOCATION.RESERVEFORTERM", 1.00);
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

double GulfReinsuranceAllocationRater::rateLoadingByAge(const GulfReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ALLOCATION.LOADINGBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceAllocationRater::rateLoadingByRoute(const GulfReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ALLOCATION.LOADINGBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceAllocationRater::rateLevyByAge(const GulfReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_ALLOCATION.LEVYBYAGE", 0.95);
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
