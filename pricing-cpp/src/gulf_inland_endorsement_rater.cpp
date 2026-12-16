// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandEndorsementRater::GulfInlandEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland endorsement");
    }
}

double GulfInlandEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandEndorsementRater::baseRate(const GulfInlandEndorsementInput& in) const {
    const double rate = lookup("GULF_INLAND_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfInlandEndorsementRater::validate(const GulfInlandEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double GulfInlandEndorsementRater::rateCommission(const GulfInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ENDORSEMENT.COMMISSION", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandEndorsementRater::rateReserveByRoute(const GulfInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ENDORSEMENT.RESERVEBYROUTE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandEndorsementRater::rateDiscountByRoute(const GulfInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ENDORSEMENT.DISCOUNTBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandEndorsementRater::rateLoadingByRoute(const GulfInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ENDORSEMENT.LOADINGBYROUTE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandEndorsementRater::rateSurchargeForPeril(const GulfInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ENDORSEMENT.SURCHARGEFORPERIL", 1.10);
    if (in.line_count > 25000000) {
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
