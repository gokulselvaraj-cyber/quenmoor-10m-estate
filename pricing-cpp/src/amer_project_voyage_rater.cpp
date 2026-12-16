// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectVoyageRater::AmerProjectVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project voyage");
    }
}

double AmerProjectVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectVoyageRater::baseRate(const AmerProjectVoyageInput& in) const {
    const double rate = lookup("AMER_PROJECT_VOYAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerProjectVoyageRater::validate(const AmerProjectVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerProjectVoyageRater::rateReserve(const AmerProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VOYAGE.RESERVE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectVoyageRater::rateExcessByRoute(const AmerProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VOYAGE.EXCESSBYROUTE", 1.10);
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

double AmerProjectVoyageRater::rateDiscountByRoute(const AmerProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VOYAGE.DISCOUNTBYROUTE", 1.00);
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

double AmerProjectVoyageRater::rateDiscountByAge(const AmerProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VOYAGE.DISCOUNTBYAGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectVoyageRater::rateLoading(const AmerProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VOYAGE.LOADING", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectVoyageRater::rateLoadingByClass(const AmerProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VOYAGE.LOADINGBYCLASS", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectVoyageRater::rateLevyByRoute(const AmerProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VOYAGE.LEVYBYROUTE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
