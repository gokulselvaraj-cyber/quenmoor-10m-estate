// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullExclusionRater::EmeaHullExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull exclusion");
    }
}

double EmeaHullExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullExclusionRater::baseRate(const EmeaHullExclusionInput& in) const {
    const double rate = lookup("EMEA_HULL_EXCLUSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaHullExclusionRater::validate(const EmeaHullExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaHullExclusionRater::rateLoadingForTerm(const EmeaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXCLUSION.LOADINGFORTERM", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullExclusionRater::rateDiscountForTerm(const EmeaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXCLUSION.DISCOUNTFORTERM", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullExclusionRater::rateBrokerageForPeril(const EmeaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXCLUSION.BROKERAGEFORPERIL", 1.00);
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

double EmeaHullExclusionRater::rateExcessByRoute(const EmeaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXCLUSION.EXCESSBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullExclusionRater::rateBrokerageByClass(const EmeaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXCLUSION.BROKERAGEBYCLASS", 1.00);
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

double EmeaHullExclusionRater::rateBrokerageByAge(const EmeaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXCLUSION.BROKERAGEBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullExclusionRater::rateSurchargeByRoute(const EmeaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXCLUSION.SURCHARGEBYROUTE", 1.25);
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

double EmeaHullExclusionRater::rateBrokerageForTerm(const EmeaHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_EXCLUSION.BROKERAGEFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
