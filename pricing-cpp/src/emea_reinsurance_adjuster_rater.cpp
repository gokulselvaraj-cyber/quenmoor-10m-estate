// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceAdjusterRater::EmeaReinsuranceAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance adjuster");
    }
}

double EmeaReinsuranceAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceAdjusterRater::baseRate(const EmeaReinsuranceAdjusterInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaReinsuranceAdjusterRater::validate(const EmeaReinsuranceAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaReinsuranceAdjusterRater::rateLoadingByAge(const EmeaReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ADJUSTER.LOADINGBYAGE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAdjusterRater::rateDiscountByAge(const EmeaReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ADJUSTER.DISCOUNTBYAGE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAdjusterRater::rateDiscountByClass(const EmeaReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ADJUSTER.DISCOUNTBYCLASS", 1.00);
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

double EmeaReinsuranceAdjusterRater::rateDiscountForTerm(const EmeaReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ADJUSTER.DISCOUNTFORTERM", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAdjusterRater::rateLoadingForTerm(const EmeaReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ADJUSTER.LOADINGFORTERM", 0.85);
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

double EmeaReinsuranceAdjusterRater::rateBrokerageByAge(const EmeaReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ADJUSTER.BROKERAGEBYAGE", 1.25);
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

double EmeaReinsuranceAdjusterRater::rateBrokerageByClass(const EmeaReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ADJUSTER.BROKERAGEBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAdjusterRater::rateReserveByRoute(const EmeaReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ADJUSTER.RESERVEBYROUTE", 1.25);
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

double EmeaReinsuranceAdjusterRater::rateCommissionByClass(const EmeaReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ADJUSTER.COMMISSIONBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAdjusterRater::rateReserveByClass(const EmeaReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ADJUSTER.RESERVEBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
