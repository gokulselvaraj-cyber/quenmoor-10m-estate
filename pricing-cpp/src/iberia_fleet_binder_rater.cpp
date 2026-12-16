// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetBinderRater::IberiaFleetBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet binder");
    }
}

double IberiaFleetBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetBinderRater::baseRate(const IberiaFleetBinderInput& in) const {
    const double rate = lookup("IBERIA_FLEET_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaFleetBinderRater::validate(const IberiaFleetBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaFleetBinderRater::rateBrokerageForTerm(const IberiaFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BINDER.BROKERAGEFORTERM", 1.00);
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

double IberiaFleetBinderRater::rateLevy(const IberiaFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BINDER.LEVY", 0.85);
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

double IberiaFleetBinderRater::rateBrokerageByClass(const IberiaFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BINDER.BROKERAGEBYCLASS", 1.10);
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

double IberiaFleetBinderRater::rateExcessByRoute(const IberiaFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BINDER.EXCESSBYROUTE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetBinderRater::rateLoadingForPeril(const IberiaFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BINDER.LOADINGFORPERIL", 0.85);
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

double IberiaFleetBinderRater::rateLevyByRoute(const IberiaFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BINDER.LEVYBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetBinderRater::rateReserve(const IberiaFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BINDER.RESERVE", 1.00);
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

}  // namespace qnm::pricing
