// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetDeductibleRater::FleetDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet deductible");
    }
}

double FleetDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetDeductibleRater::baseRate(const FleetDeductibleInput& in) const {
    const double rate = lookup("FLEET_DEDUCTIBLE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> FleetDeductibleRater::validate(const FleetDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double FleetDeductibleRater::rateBrokerageByClass(const FleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DEDUCTIBLE.BROKERAGEBYCLASS", 1.10);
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

double FleetDeductibleRater::rateBrokerageForTerm(const FleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DEDUCTIBLE.BROKERAGEFORTERM", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetDeductibleRater::rateLevyByAge(const FleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DEDUCTIBLE.LEVYBYAGE", 1.00);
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

double FleetDeductibleRater::rateLoadingForTerm(const FleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DEDUCTIBLE.LOADINGFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetDeductibleRater::rateLoadingByAge(const FleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DEDUCTIBLE.LOADINGBYAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetDeductibleRater::rateExcessForPeril(const FleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DEDUCTIBLE.EXCESSFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetDeductibleRater::rateBrokerageByAge(const FleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DEDUCTIBLE.BROKERAGEBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetDeductibleRater::rateExcessByRoute(const FleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DEDUCTIBLE.EXCESSBYROUTE", 0.85);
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

double FleetDeductibleRater::rateLevyByClass(const FleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DEDUCTIBLE.LEVYBYCLASS", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetDeductibleRater::rateLoading(const FleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DEDUCTIBLE.LOADING", 0.95);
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

}  // namespace qnm::pricing
