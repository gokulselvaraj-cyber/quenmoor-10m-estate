// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectAllocationRater::AmerProjectAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project allocation");
    }
}

double AmerProjectAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectAllocationRater::baseRate(const AmerProjectAllocationInput& in) const {
    const double rate = lookup("AMER_PROJECT_ALLOCATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> AmerProjectAllocationRater::validate(const AmerProjectAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerProjectAllocationRater::rateReserve(const AmerProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ALLOCATION.RESERVE", 1.10);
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

double AmerProjectAllocationRater::rateExcessByRoute(const AmerProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ALLOCATION.EXCESSBYROUTE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectAllocationRater::rateDiscountForPeril(const AmerProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ALLOCATION.DISCOUNTFORPERIL", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectAllocationRater::rateSurchargeForTerm(const AmerProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_ALLOCATION.SURCHARGEFORTERM", 1.00);
    if (in.exposure_amount > 50000) {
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
