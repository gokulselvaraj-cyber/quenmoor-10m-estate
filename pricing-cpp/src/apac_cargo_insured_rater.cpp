// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoInsuredRater::ApacCargoInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo insured");
    }
}

double ApacCargoInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoInsuredRater::baseRate(const ApacCargoInsuredInput& in) const {
    const double rate = lookup("APAC_CARGO_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacCargoInsuredRater::validate(const ApacCargoInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacCargoInsuredRater::rateSurchargeByAge(const ApacCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSURED.SURCHARGEBYAGE", 1.00);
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

double ApacCargoInsuredRater::rateBrokerageForTerm(const ApacCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSURED.BROKERAGEFORTERM", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoInsuredRater::rateLevyByClass(const ApacCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSURED.LEVYBYCLASS", 1.00);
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

double ApacCargoInsuredRater::rateSurchargeByClass(const ApacCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSURED.SURCHARGEBYCLASS", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoInsuredRater::rateDiscountForTerm(const ApacCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSURED.DISCOUNTFORTERM", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoInsuredRater::rateLevyForPeril(const ApacCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSURED.LEVYFORPERIL", 0.95);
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

double ApacCargoInsuredRater::rateExcess(const ApacCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSURED.EXCESS", 1.00);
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

double ApacCargoInsuredRater::rateExcessForPeril(const ApacCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSURED.EXCESSFORPERIL", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
