// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectCancellationRater::AmerProjectCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project cancellation");
    }
}

double AmerProjectCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectCancellationRater::baseRate(const AmerProjectCancellationInput& in) const {
    const double rate = lookup("AMER_PROJECT_CANCELLATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerProjectCancellationRater::validate(const AmerProjectCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerProjectCancellationRater::rateCommissionByRoute(const AmerProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CANCELLATION.COMMISSIONBYROUTE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCancellationRater::rateBrokerageByRoute(const AmerProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CANCELLATION.BROKERAGEBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCancellationRater::rateExcessByAge(const AmerProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CANCELLATION.EXCESSBYAGE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCancellationRater::rateExcessForTerm(const AmerProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CANCELLATION.EXCESSFORTERM", 1.25);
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

double AmerProjectCancellationRater::rateDiscountForTerm(const AmerProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CANCELLATION.DISCOUNTFORTERM", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
