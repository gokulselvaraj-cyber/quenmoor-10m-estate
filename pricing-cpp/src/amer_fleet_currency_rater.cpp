// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetCurrencyRater::AmerFleetCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet currency");
    }
}

double AmerFleetCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetCurrencyRater::baseRate(const AmerFleetCurrencyInput& in) const {
    const double rate = lookup("AMER_FLEET_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerFleetCurrencyRater::validate(const AmerFleetCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerFleetCurrencyRater::rateReserve(const AmerFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CURRENCY.RESERVE", 1.00);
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

double AmerFleetCurrencyRater::rateSurcharge(const AmerFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CURRENCY.SURCHARGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCurrencyRater::rateCommissionByClass(const AmerFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CURRENCY.COMMISSIONBYCLASS", 1.25);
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

double AmerFleetCurrencyRater::rateLevyByClass(const AmerFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CURRENCY.LEVYBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCurrencyRater::rateExcessByAge(const AmerFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CURRENCY.EXCESSBYAGE", 0.95);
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

double AmerFleetCurrencyRater::rateSurchargeForPeril(const AmerFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CURRENCY.SURCHARGEFORPERIL", 0.85);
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

double AmerFleetCurrencyRater::rateLevyForTerm(const AmerFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CURRENCY.LEVYFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCurrencyRater::rateSurchargeByRoute(const AmerFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CURRENCY.SURCHARGEBYROUTE", 0.95);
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

double AmerFleetCurrencyRater::rateDiscountForPeril(const AmerFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CURRENCY.DISCOUNTFORPERIL", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCurrencyRater::rateBrokerageByAge(const AmerFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CURRENCY.BROKERAGEBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCurrencyRater::rateDiscountForTerm(const AmerFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CURRENCY.DISCOUNTFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
