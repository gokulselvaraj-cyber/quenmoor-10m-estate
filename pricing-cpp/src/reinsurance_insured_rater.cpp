// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceInsuredRater::ReinsuranceInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance insured");
    }
}

double ReinsuranceInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceInsuredRater::baseRate(const ReinsuranceInsuredInput& in) const {
    const double rate = lookup("REINSURANCE_INSURED.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ReinsuranceInsuredRater::validate(const ReinsuranceInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ReinsuranceInsuredRater::rateExcessForPeril(const ReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSURED.EXCESSFORPERIL", 0.85);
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

double ReinsuranceInsuredRater::rateLevyByRoute(const ReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSURED.LEVYBYROUTE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInsuredRater::rateCommissionByClass(const ReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSURED.COMMISSIONBYCLASS", 1.25);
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

double ReinsuranceInsuredRater::rateDiscountByRoute(const ReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSURED.DISCOUNTBYROUTE", 1.00);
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

double ReinsuranceInsuredRater::rateSurcharge(const ReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSURED.SURCHARGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
