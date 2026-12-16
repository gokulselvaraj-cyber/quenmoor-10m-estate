// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineAdjusterRater::IberiaMarineAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine adjuster");
    }
}

double IberiaMarineAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineAdjusterRater::baseRate(const IberiaMarineAdjusterInput& in) const {
    const double rate = lookup("IBERIA_MARINE_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaMarineAdjusterRater::validate(const IberiaMarineAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double IberiaMarineAdjusterRater::rateCommissionByAge(const IberiaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ADJUSTER.COMMISSIONBYAGE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineAdjusterRater::rateDiscount(const IberiaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ADJUSTER.DISCOUNT", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineAdjusterRater::rateCommissionForTerm(const IberiaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ADJUSTER.COMMISSIONFORTERM", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineAdjusterRater::rateLevyByAge(const IberiaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ADJUSTER.LEVYBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineAdjusterRater::rateReserveForPeril(const IberiaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ADJUSTER.RESERVEFORPERIL", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineAdjusterRater::rateLevyForPeril(const IberiaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ADJUSTER.LEVYFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineAdjusterRater::rateExcessByClass(const IberiaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ADJUSTER.EXCESSBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineAdjusterRater::rateLoadingForTerm(const IberiaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ADJUSTER.LOADINGFORTERM", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineAdjusterRater::rateLoadingByAge(const IberiaMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_ADJUSTER.LOADINGBYAGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
