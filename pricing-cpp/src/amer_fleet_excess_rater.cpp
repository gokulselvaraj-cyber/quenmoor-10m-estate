// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetExcessRater::AmerFleetExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet excess");
    }
}

double AmerFleetExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetExcessRater::baseRate(const AmerFleetExcessInput& in) const {
    const double rate = lookup("AMER_FLEET_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerFleetExcessRater::validate(const AmerFleetExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerFleetExcessRater::rateLoadingForPeril(const AmerFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCESS.LOADINGFORPERIL", 0.85);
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

double AmerFleetExcessRater::rateSurcharge(const AmerFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCESS.SURCHARGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExcessRater::rateDiscountByRoute(const AmerFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCESS.DISCOUNTBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExcessRater::rateLevy(const AmerFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCESS.LEVY", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExcessRater::rateSurchargeForPeril(const AmerFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCESS.SURCHARGEFORPERIL", 1.00);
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

double AmerFleetExcessRater::rateDiscountForPeril(const AmerFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCESS.DISCOUNTFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExcessRater::rateLoading(const AmerFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCESS.LOADING", 0.95);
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

double AmerFleetExcessRater::rateLevyForTerm(const AmerFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCESS.LEVYFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExcessRater::rateSurchargeByRoute(const AmerFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCESS.SURCHARGEBYROUTE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExcessRater::rateLoadingByRoute(const AmerFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCESS.LOADINGBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExcessRater::rateLoadingByAge(const AmerFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCESS.LOADINGBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExcessRater::rateBrokerageForPeril(const AmerFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCESS.BROKERAGEFORPERIL", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExcessRater::rateReserveForTerm(const AmerFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXCESS.RESERVEFORTERM", 0.95);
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

}  // namespace qnm::pricing
