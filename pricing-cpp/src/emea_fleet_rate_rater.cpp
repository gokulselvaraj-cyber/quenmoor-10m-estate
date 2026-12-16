// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetRateRater::EmeaFleetRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet rate");
    }
}

double EmeaFleetRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetRateRater::baseRate(const EmeaFleetRateInput& in) const {
    const double rate = lookup("EMEA_FLEET_RATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaFleetRateRater::validate(const EmeaFleetRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaFleetRateRater::rateLoading(const EmeaFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RATE.LOADING", 0.95);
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

double EmeaFleetRateRater::rateLevyByClass(const EmeaFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RATE.LEVYBYCLASS", 1.10);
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

double EmeaFleetRateRater::rateSurchargeByClass(const EmeaFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RATE.SURCHARGEBYCLASS", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRateRater::rateDiscountByAge(const EmeaFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RATE.DISCOUNTBYAGE", 1.10);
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

double EmeaFleetRateRater::rateDiscountByRoute(const EmeaFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RATE.DISCOUNTBYROUTE", 1.00);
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

double EmeaFleetRateRater::rateExcessByClass(const EmeaFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RATE.EXCESSBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRateRater::rateLoadingByRoute(const EmeaFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RATE.LOADINGBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRateRater::rateBrokerageByClass(const EmeaFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RATE.BROKERAGEBYCLASS", 0.85);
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

double EmeaFleetRateRater::rateCommission(const EmeaFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RATE.COMMISSION", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRateRater::rateExcessForTerm(const EmeaFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RATE.EXCESSFORTERM", 1.25);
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

double EmeaFleetRateRater::rateLevyForTerm(const EmeaFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RATE.LEVYFORTERM", 1.00);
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

double EmeaFleetRateRater::rateBrokerageByRoute(const EmeaFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RATE.BROKERAGEBYROUTE", 0.95);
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

double EmeaFleetRateRater::rateReserveForPeril(const EmeaFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RATE.RESERVEFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
