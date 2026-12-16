// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectPortRater::AmerProjectPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project port");
    }
}

double AmerProjectPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectPortRater::baseRate(const AmerProjectPortInput& in) const {
    const double rate = lookup("AMER_PROJECT_PORT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerProjectPortRater::validate(const AmerProjectPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerProjectPortRater::rateLoading(const AmerProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PORT.LOADING", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPortRater::rateLoadingForTerm(const AmerProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PORT.LOADINGFORTERM", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPortRater::rateBrokerageForTerm(const AmerProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PORT.BROKERAGEFORTERM", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPortRater::rateSurcharge(const AmerProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PORT.SURCHARGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPortRater::rateDiscountForPeril(const AmerProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PORT.DISCOUNTFORPERIL", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
