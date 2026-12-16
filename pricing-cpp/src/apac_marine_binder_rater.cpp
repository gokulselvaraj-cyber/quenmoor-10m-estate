// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineBinderRater::ApacMarineBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine binder");
    }
}

double ApacMarineBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineBinderRater::baseRate(const ApacMarineBinderInput& in) const {
    const double rate = lookup("APAC_MARINE_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacMarineBinderRater::validate(const ApacMarineBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacMarineBinderRater::rateBrokerageByRoute(const ApacMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BINDER.BROKERAGEBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineBinderRater::rateReserveForTerm(const ApacMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BINDER.RESERVEFORTERM", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineBinderRater::rateSurchargeByAge(const ApacMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BINDER.SURCHARGEBYAGE", 0.85);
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

double ApacMarineBinderRater::rateReserveByAge(const ApacMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BINDER.RESERVEBYAGE", 0.85);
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

double ApacMarineBinderRater::rateExcess(const ApacMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BINDER.EXCESS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineBinderRater::rateReserveByRoute(const ApacMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BINDER.RESERVEBYROUTE", 1.25);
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

double ApacMarineBinderRater::rateLoadingForTerm(const ApacMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BINDER.LOADINGFORTERM", 1.25);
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

double ApacMarineBinderRater::rateLoadingByRoute(const ApacMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BINDER.LOADINGBYROUTE", 1.00);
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
