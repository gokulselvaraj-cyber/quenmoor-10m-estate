// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandRetrocessionRater::AmerInlandRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland retrocession");
    }
}

double AmerInlandRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandRetrocessionRater::baseRate(const AmerInlandRetrocessionInput& in) const {
    const double rate = lookup("AMER_INLAND_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerInlandRetrocessionRater::validate(const AmerInlandRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerInlandRetrocessionRater::rateBrokerageByClass(const AmerInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RETROCESSION.BROKERAGEBYCLASS", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRetrocessionRater::rateLevyByRoute(const AmerInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RETROCESSION.LEVYBYROUTE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRetrocessionRater::rateSurcharge(const AmerInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RETROCESSION.SURCHARGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRetrocessionRater::rateLevy(const AmerInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RETROCESSION.LEVY", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRetrocessionRater::rateExcessForPeril(const AmerInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RETROCESSION.EXCESSFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRetrocessionRater::rateLevyByClass(const AmerInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RETROCESSION.LEVYBYCLASS", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRetrocessionRater::rateExcess(const AmerInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RETROCESSION.EXCESS", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRetrocessionRater::rateCommission(const AmerInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RETROCESSION.COMMISSION", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
