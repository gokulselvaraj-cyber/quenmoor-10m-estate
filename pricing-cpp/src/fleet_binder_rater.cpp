// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetBinderRater::FleetBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet binder");
    }
}

double FleetBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetBinderRater::baseRate(const FleetBinderInput& in) const {
    const double rate = lookup("FLEET_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> FleetBinderRater::validate(const FleetBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double FleetBinderRater::rateLevyByClass(const FleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_BINDER.LEVYBYCLASS", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetBinderRater::rateReserveForPeril(const FleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_BINDER.RESERVEFORPERIL", 0.85);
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

double FleetBinderRater::rateExcessByAge(const FleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_BINDER.EXCESSBYAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetBinderRater::rateExcessForTerm(const FleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_BINDER.EXCESSFORTERM", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetBinderRater::rateBrokerage(const FleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_BINDER.BROKERAGE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetBinderRater::rateBrokerageByAge(const FleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_BINDER.BROKERAGEBYAGE", 1.00);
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

double FleetBinderRater::rateLoadingForTerm(const FleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_BINDER.LOADINGFORTERM", 0.85);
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

}  // namespace qnm::pricing
