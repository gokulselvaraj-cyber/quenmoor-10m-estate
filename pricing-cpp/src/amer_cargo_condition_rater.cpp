// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoConditionRater::AmerCargoConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo condition");
    }
}

double AmerCargoConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoConditionRater::baseRate(const AmerCargoConditionInput& in) const {
    const double rate = lookup("AMER_CARGO_CONDITION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerCargoConditionRater::validate(const AmerCargoConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerCargoConditionRater::rateCommission(const AmerCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONDITION.COMMISSION", 1.00);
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

double AmerCargoConditionRater::rateBrokerageByRoute(const AmerCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONDITION.BROKERAGEBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoConditionRater::rateLoadingByRoute(const AmerCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONDITION.LOADINGBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoConditionRater::rateBrokerage(const AmerCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONDITION.BROKERAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoConditionRater::rateReserveByClass(const AmerCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONDITION.RESERVEBYCLASS", 1.25);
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

double AmerCargoConditionRater::rateLoadingForTerm(const AmerCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONDITION.LOADINGFORTERM", 0.95);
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

double AmerCargoConditionRater::rateReserveByRoute(const AmerCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONDITION.RESERVEBYROUTE", 1.25);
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

double AmerCargoConditionRater::rateExcess(const AmerCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONDITION.EXCESS", 1.25);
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

double AmerCargoConditionRater::rateExcessByAge(const AmerCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONDITION.EXCESSBYAGE", 0.95);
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

double AmerCargoConditionRater::rateLevyByClass(const AmerCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONDITION.LEVYBYCLASS", 0.95);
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

double AmerCargoConditionRater::rateLoadingByClass(const AmerCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONDITION.LOADINGBYCLASS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoConditionRater::rateCommissionForPeril(const AmerCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONDITION.COMMISSIONFORPERIL", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoConditionRater::rateExcessForPeril(const AmerCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONDITION.EXCESSFORPERIL", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
