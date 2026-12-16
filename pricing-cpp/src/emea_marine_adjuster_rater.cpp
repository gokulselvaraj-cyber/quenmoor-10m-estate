// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineAdjusterRater::EmeaMarineAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine adjuster");
    }
}

double EmeaMarineAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineAdjusterRater::baseRate(const EmeaMarineAdjusterInput& in) const {
    const double rate = lookup("EMEA_MARINE_ADJUSTER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaMarineAdjusterRater::validate(const EmeaMarineAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaMarineAdjusterRater::rateLoadingForTerm(const EmeaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ADJUSTER.LOADINGFORTERM", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAdjusterRater::rateLoadingByRoute(const EmeaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ADJUSTER.LOADINGBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAdjusterRater::rateSurchargeByClass(const EmeaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ADJUSTER.SURCHARGEBYCLASS", 1.10);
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

double EmeaMarineAdjusterRater::rateLevyByRoute(const EmeaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ADJUSTER.LEVYBYROUTE", 1.10);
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

double EmeaMarineAdjusterRater::rateBrokerage(const EmeaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ADJUSTER.BROKERAGE", 1.10);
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

double EmeaMarineAdjusterRater::rateDiscount(const EmeaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ADJUSTER.DISCOUNT", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAdjusterRater::rateSurchargeByRoute(const EmeaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ADJUSTER.SURCHARGEBYROUTE", 1.25);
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

double EmeaMarineAdjusterRater::rateBrokerageByClass(const EmeaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ADJUSTER.BROKERAGEBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAdjusterRater::rateLevyForTerm(const EmeaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ADJUSTER.LEVYFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
