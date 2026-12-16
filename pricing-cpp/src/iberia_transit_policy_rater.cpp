// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitPolicyRater::IberiaTransitPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit policy");
    }
}

double IberiaTransitPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitPolicyRater::baseRate(const IberiaTransitPolicyInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_POLICY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaTransitPolicyRater::validate(const IberiaTransitPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaTransitPolicyRater::rateBrokerageForTerm(const IberiaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_POLICY.BROKERAGEFORTERM", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPolicyRater::rateLoadingByClass(const IberiaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_POLICY.LOADINGBYCLASS", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPolicyRater::rateDiscount(const IberiaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_POLICY.DISCOUNT", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPolicyRater::rateSurchargeForTerm(const IberiaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_POLICY.SURCHARGEFORTERM", 0.85);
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

double IberiaTransitPolicyRater::rateReserve(const IberiaTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_POLICY.RESERVE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
