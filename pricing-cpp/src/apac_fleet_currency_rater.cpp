// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetCurrencyRater::ApacFleetCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet currency");
    }
}

double ApacFleetCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetCurrencyRater::baseRate(const ApacFleetCurrencyInput& in) const {
    const double rate = lookup("APAC_FLEET_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacFleetCurrencyRater::validate(const ApacFleetCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacFleetCurrencyRater::rateLoadingForPeril(const ApacFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CURRENCY.LOADINGFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCurrencyRater::rateSurcharge(const ApacFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CURRENCY.SURCHARGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCurrencyRater::rateLevyForTerm(const ApacFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CURRENCY.LEVYFORTERM", 1.00);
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

double ApacFleetCurrencyRater::rateSurchargeForPeril(const ApacFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CURRENCY.SURCHARGEFORPERIL", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCurrencyRater::rateReserveForTerm(const ApacFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CURRENCY.RESERVEFORTERM", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCurrencyRater::rateBrokerageByAge(const ApacFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CURRENCY.BROKERAGEBYAGE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCurrencyRater::rateCommissionByClass(const ApacFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CURRENCY.COMMISSIONBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
