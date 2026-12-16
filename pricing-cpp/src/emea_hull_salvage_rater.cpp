// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullSalvageRater::EmeaHullSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull salvage");
    }
}

double EmeaHullSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullSalvageRater::baseRate(const EmeaHullSalvageInput& in) const {
    const double rate = lookup("EMEA_HULL_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaHullSalvageRater::validate(const EmeaHullSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaHullSalvageRater::rateCommissionByRoute(const EmeaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SALVAGE.COMMISSIONBYROUTE", 1.10);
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

double EmeaHullSalvageRater::rateDiscountForTerm(const EmeaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SALVAGE.DISCOUNTFORTERM", 0.85);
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

double EmeaHullSalvageRater::rateCommissionByAge(const EmeaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SALVAGE.COMMISSIONBYAGE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullSalvageRater::rateSurchargeByAge(const EmeaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SALVAGE.SURCHARGEBYAGE", 1.25);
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

double EmeaHullSalvageRater::rateReserveForTerm(const EmeaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SALVAGE.RESERVEFORTERM", 0.95);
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

double EmeaHullSalvageRater::rateBrokerageByAge(const EmeaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SALVAGE.BROKERAGEBYAGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullSalvageRater::rateLevy(const EmeaHullSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SALVAGE.LEVY", 0.85);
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

}  // namespace qnm::pricing
