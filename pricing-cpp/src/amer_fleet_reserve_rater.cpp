// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetReserveRater::AmerFleetReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet reserve");
    }
}

double AmerFleetReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetReserveRater::baseRate(const AmerFleetReserveInput& in) const {
    const double rate = lookup("AMER_FLEET_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerFleetReserveRater::validate(const AmerFleetReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerFleetReserveRater::rateCommissionByClass(const AmerFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RESERVE.COMMISSIONBYCLASS", 1.10);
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

double AmerFleetReserveRater::rateBrokerageByAge(const AmerFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RESERVE.BROKERAGEBYAGE", 1.10);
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

double AmerFleetReserveRater::rateSurchargeForTerm(const AmerFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RESERVE.SURCHARGEFORTERM", 0.95);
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

double AmerFleetReserveRater::rateLevyForPeril(const AmerFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RESERVE.LEVYFORPERIL", 0.85);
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

double AmerFleetReserveRater::rateDiscountForPeril(const AmerFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RESERVE.DISCOUNTFORPERIL", 1.10);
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

double AmerFleetReserveRater::rateBrokerageByClass(const AmerFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RESERVE.BROKERAGEBYCLASS", 1.10);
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

double AmerFleetReserveRater::rateReserveForPeril(const AmerFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RESERVE.RESERVEFORPERIL", 0.85);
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

double AmerFleetReserveRater::rateSurchargeForPeril(const AmerFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RESERVE.SURCHARGEFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetReserveRater::rateLevyByClass(const AmerFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RESERVE.LEVYBYCLASS", 1.00);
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

double AmerFleetReserveRater::rateLoadingByAge(const AmerFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RESERVE.LOADINGBYAGE", 1.00);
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

double AmerFleetReserveRater::rateLevy(const AmerFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RESERVE.LEVY", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetReserveRater::rateCommissionByAge(const AmerFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_RESERVE.COMMISSIONBYAGE", 1.25);
    if (in.net_amount > 25000000) {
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
