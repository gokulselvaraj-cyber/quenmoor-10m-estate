// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandExcessRater::IberiaInlandExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland excess");
    }
}

double IberiaInlandExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandExcessRater::baseRate(const IberiaInlandExcessInput& in) const {
    const double rate = lookup("IBERIA_INLAND_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaInlandExcessRater::validate(const IberiaInlandExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaInlandExcessRater::rateCommissionForTerm(const IberiaInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCESS.COMMISSIONFORTERM", 1.10);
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

double IberiaInlandExcessRater::rateBrokerageForPeril(const IberiaInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCESS.BROKERAGEFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandExcessRater::rateLevyByClass(const IberiaInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCESS.LEVYBYCLASS", 1.25);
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

double IberiaInlandExcessRater::rateExcessForPeril(const IberiaInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCESS.EXCESSFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandExcessRater::rateBrokerage(const IberiaInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCESS.BROKERAGE", 1.00);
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

double IberiaInlandExcessRater::rateExcessForTerm(const IberiaInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCESS.EXCESSFORTERM", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandExcessRater::rateCommissionForPeril(const IberiaInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCESS.COMMISSIONFORPERIL", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
