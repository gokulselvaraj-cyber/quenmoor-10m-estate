// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandPortRater::AmerInlandPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland port");
    }
}

double AmerInlandPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandPortRater::baseRate(const AmerInlandPortInput& in) const {
    const double rate = lookup("AMER_INLAND_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerInlandPortRater::validate(const AmerInlandPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerInlandPortRater::rateLoadingByRoute(const AmerInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PORT.LOADINGBYROUTE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPortRater::rateSurchargeByRoute(const AmerInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PORT.SURCHARGEBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPortRater::rateLevyByRoute(const AmerInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PORT.LEVYBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandPortRater::rateLoadingByClass(const AmerInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PORT.LOADINGBYCLASS", 1.10);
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

double AmerInlandPortRater::rateLoadingForPeril(const AmerInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_PORT.LOADINGFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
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
