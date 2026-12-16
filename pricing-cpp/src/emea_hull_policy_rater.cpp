// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullPolicyRater::EmeaHullPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull policy");
    }
}

double EmeaHullPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullPolicyRater::baseRate(const EmeaHullPolicyInput& in) const {
    const double rate = lookup("EMEA_HULL_POLICY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaHullPolicyRater::validate(const EmeaHullPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaHullPolicyRater::rateSurchargeByRoute(const EmeaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_POLICY.SURCHARGEBYROUTE", 1.00);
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

double EmeaHullPolicyRater::rateReserveForTerm(const EmeaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_POLICY.RESERVEFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullPolicyRater::rateDiscountByRoute(const EmeaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_POLICY.DISCOUNTBYROUTE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullPolicyRater::rateDiscount(const EmeaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_POLICY.DISCOUNT", 0.95);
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

double EmeaHullPolicyRater::rateReserveByRoute(const EmeaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_POLICY.RESERVEBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullPolicyRater::rateReserveForPeril(const EmeaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_POLICY.RESERVEFORPERIL", 1.25);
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

double EmeaHullPolicyRater::rateSurcharge(const EmeaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_POLICY.SURCHARGE", 1.00);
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

double EmeaHullPolicyRater::rateLevy(const EmeaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_POLICY.LEVY", 0.95);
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

double EmeaHullPolicyRater::rateBrokerageForTerm(const EmeaHullPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_POLICY.BROKERAGEFORTERM", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
