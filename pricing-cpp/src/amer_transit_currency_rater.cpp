// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitCurrencyRater::AmerTransitCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit currency");
    }
}

double AmerTransitCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitCurrencyRater::baseRate(const AmerTransitCurrencyInput& in) const {
    const double rate = lookup("AMER_TRANSIT_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerTransitCurrencyRater::validate(const AmerTransitCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerTransitCurrencyRater::rateExcessForPeril(const AmerTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CURRENCY.EXCESSFORPERIL", 1.25);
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

double AmerTransitCurrencyRater::rateLevyByClass(const AmerTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CURRENCY.LEVYBYCLASS", 1.25);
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

double AmerTransitCurrencyRater::rateBrokerage(const AmerTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CURRENCY.BROKERAGE", 1.00);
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

double AmerTransitCurrencyRater::rateReserveForPeril(const AmerTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CURRENCY.RESERVEFORPERIL", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCurrencyRater::rateReserveByClass(const AmerTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CURRENCY.RESERVEBYCLASS", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCurrencyRater::rateSurchargeForPeril(const AmerTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CURRENCY.SURCHARGEFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCurrencyRater::rateExcessForTerm(const AmerTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CURRENCY.EXCESSFORTERM", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCurrencyRater::rateDiscountForTerm(const AmerTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CURRENCY.DISCOUNTFORTERM", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCurrencyRater::rateDiscount(const AmerTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CURRENCY.DISCOUNT", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCurrencyRater::rateReserveByRoute(const AmerTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CURRENCY.RESERVEBYROUTE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCurrencyRater::rateCommission(const AmerTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CURRENCY.COMMISSION", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitCurrencyRater::rateCommissionForTerm(const AmerTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CURRENCY.COMMISSIONFORTERM", 1.00);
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

double AmerTransitCurrencyRater::rateBrokerageByRoute(const AmerTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CURRENCY.BROKERAGEBYROUTE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
