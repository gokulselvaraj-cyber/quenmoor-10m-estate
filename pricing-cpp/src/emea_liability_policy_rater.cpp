// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityPolicyRater::EmeaLiabilityPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability policy");
    }
}

double EmeaLiabilityPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityPolicyRater::baseRate(const EmeaLiabilityPolicyInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityPolicyRater::validate(const EmeaLiabilityPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaLiabilityPolicyRater::rateLoading(const EmeaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_POLICY.LOADING", 0.85);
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

double EmeaLiabilityPolicyRater::rateSurchargeByClass(const EmeaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_POLICY.SURCHARGEBYCLASS", 1.10);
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

double EmeaLiabilityPolicyRater::rateBrokerage(const EmeaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_POLICY.BROKERAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPolicyRater::rateLevyByAge(const EmeaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_POLICY.LEVYBYAGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPolicyRater::rateBrokerageByRoute(const EmeaLiabilityPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_POLICY.BROKERAGEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
