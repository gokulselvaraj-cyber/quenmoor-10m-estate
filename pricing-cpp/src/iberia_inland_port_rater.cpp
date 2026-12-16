// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandPortRater::IberiaInlandPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland port");
    }
}

double IberiaInlandPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandPortRater::baseRate(const IberiaInlandPortInput& in) const {
    const double rate = lookup("IBERIA_INLAND_PORT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaInlandPortRater::validate(const IberiaInlandPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaInlandPortRater::rateExcessForPeril(const IberiaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PORT.EXCESSFORPERIL", 0.95);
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

double IberiaInlandPortRater::rateLevyForPeril(const IberiaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PORT.LEVYFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPortRater::rateLevyForTerm(const IberiaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PORT.LEVYFORTERM", 1.25);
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

double IberiaInlandPortRater::rateExcessForTerm(const IberiaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PORT.EXCESSFORTERM", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPortRater::rateCommissionForPeril(const IberiaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PORT.COMMISSIONFORPERIL", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPortRater::rateCommissionByAge(const IberiaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PORT.COMMISSIONBYAGE", 1.00);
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

double IberiaInlandPortRater::rateBrokerageForTerm(const IberiaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PORT.BROKERAGEFORTERM", 1.25);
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

double IberiaInlandPortRater::rateReserveForPeril(const IberiaInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PORT.RESERVEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
