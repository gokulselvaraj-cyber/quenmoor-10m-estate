// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetBinderRater::NordicFleetBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet binder");
    }
}

double NordicFleetBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetBinderRater::baseRate(const NordicFleetBinderInput& in) const {
    const double rate = lookup("NORDIC_FLEET_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicFleetBinderRater::validate(const NordicFleetBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicFleetBinderRater::rateBrokerageForPeril(const NordicFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BINDER.BROKERAGEFORPERIL", 1.25);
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

double NordicFleetBinderRater::rateDiscount(const NordicFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BINDER.DISCOUNT", 1.25);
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

double NordicFleetBinderRater::rateBrokerageForTerm(const NordicFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BINDER.BROKERAGEFORTERM", 0.85);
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

double NordicFleetBinderRater::rateReserve(const NordicFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BINDER.RESERVE", 1.25);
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

double NordicFleetBinderRater::rateLoadingByAge(const NordicFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BINDER.LOADINGBYAGE", 1.10);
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

double NordicFleetBinderRater::rateSurchargeForTerm(const NordicFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BINDER.SURCHARGEFORTERM", 0.95);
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

double NordicFleetBinderRater::rateLevyByRoute(const NordicFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BINDER.LEVYBYROUTE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetBinderRater::rateSurcharge(const NordicFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BINDER.SURCHARGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetBinderRater::rateReserveForTerm(const NordicFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BINDER.RESERVEFORTERM", 0.95);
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

double NordicFleetBinderRater::rateExcessForPeril(const NordicFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BINDER.EXCESSFORPERIL", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
