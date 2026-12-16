// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandInstalmentRater::GulfInlandInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland instalment");
    }
}

double GulfInlandInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandInstalmentRater::baseRate(const GulfInlandInstalmentInput& in) const {
    const double rate = lookup("GULF_INLAND_INSTALMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfInlandInstalmentRater::validate(const GulfInlandInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double GulfInlandInstalmentRater::rateLevy(const GulfInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSTALMENT.LEVY", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInstalmentRater::rateBrokerage(const GulfInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSTALMENT.BROKERAGE", 1.00);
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

double GulfInlandInstalmentRater::rateBrokerageByAge(const GulfInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSTALMENT.BROKERAGEBYAGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInstalmentRater::rateReserveForTerm(const GulfInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSTALMENT.RESERVEFORTERM", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInstalmentRater::rateBrokerageForPeril(const GulfInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSTALMENT.BROKERAGEFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInstalmentRater::rateLevyForTerm(const GulfInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSTALMENT.LEVYFORTERM", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInstalmentRater::rateReserveByClass(const GulfInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSTALMENT.RESERVEBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInstalmentRater::rateExcessForPeril(const GulfInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSTALMENT.EXCESSFORPERIL", 1.10);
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

}  // namespace qnm::pricing
