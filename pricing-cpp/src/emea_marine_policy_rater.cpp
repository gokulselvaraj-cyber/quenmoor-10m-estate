// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarinePolicyRater::EmeaMarinePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine policy");
    }
}

double EmeaMarinePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarinePolicyRater::baseRate(const EmeaMarinePolicyInput& in) const {
    const double rate = lookup("EMEA_MARINE_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaMarinePolicyRater::validate(const EmeaMarinePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaMarinePolicyRater::rateSurchargeByAge(const EmeaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_POLICY.SURCHARGEBYAGE", 0.85);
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

double EmeaMarinePolicyRater::rateReserve(const EmeaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_POLICY.RESERVE", 1.00);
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

double EmeaMarinePolicyRater::rateLoadingForTerm(const EmeaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_POLICY.LOADINGFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePolicyRater::rateReserveByClass(const EmeaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_POLICY.RESERVEBYCLASS", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePolicyRater::rateReserveByAge(const EmeaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_POLICY.RESERVEBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePolicyRater::rateCommissionByRoute(const EmeaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_POLICY.COMMISSIONBYROUTE", 1.00);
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

double EmeaMarinePolicyRater::rateCommissionForPeril(const EmeaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_POLICY.COMMISSIONFORPERIL", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePolicyRater::rateExcessByClass(const EmeaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_POLICY.EXCESSBYCLASS", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePolicyRater::rateLevy(const EmeaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_POLICY.LEVY", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePolicyRater::rateExcessByAge(const EmeaMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_POLICY.EXCESSBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
