// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandInsuredRater::IberiaInlandInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland insured");
    }
}

double IberiaInlandInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandInsuredRater::baseRate(const IberiaInlandInsuredInput& in) const {
    const double rate = lookup("IBERIA_INLAND_INSURED.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaInlandInsuredRater::validate(const IberiaInlandInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double IberiaInlandInsuredRater::rateDiscountByRoute(const IberiaInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INSURED.DISCOUNTBYROUTE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandInsuredRater::rateSurcharge(const IberiaInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INSURED.SURCHARGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandInsuredRater::rateCommission(const IberiaInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INSURED.COMMISSION", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandInsuredRater::rateReserveByAge(const IberiaInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INSURED.RESERVEBYAGE", 1.25);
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

}  // namespace qnm::pricing
