// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitCurrencyRater::NordicTransitCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit currency");
    }
}

double NordicTransitCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitCurrencyRater::baseRate(const NordicTransitCurrencyInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicTransitCurrencyRater::validate(const NordicTransitCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicTransitCurrencyRater::rateReserve(const NordicTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CURRENCY.RESERVE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCurrencyRater::rateBrokerageByAge(const NordicTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CURRENCY.BROKERAGEBYAGE", 1.25);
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

double NordicTransitCurrencyRater::rateDiscountForTerm(const NordicTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CURRENCY.DISCOUNTFORTERM", 1.25);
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

double NordicTransitCurrencyRater::rateSurchargeByAge(const NordicTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CURRENCY.SURCHARGEBYAGE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCurrencyRater::rateCommissionByClass(const NordicTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CURRENCY.COMMISSIONBYCLASS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCurrencyRater::rateLoadingByRoute(const NordicTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CURRENCY.LOADINGBYROUTE", 1.00);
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

double NordicTransitCurrencyRater::rateSurchargeByClass(const NordicTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CURRENCY.SURCHARGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCurrencyRater::rateExcess(const NordicTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CURRENCY.EXCESS", 0.95);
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

double NordicTransitCurrencyRater::rateBrokerageForTerm(const NordicTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CURRENCY.BROKERAGEFORTERM", 0.95);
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

double NordicTransitCurrencyRater::rateDiscountForPeril(const NordicTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CURRENCY.DISCOUNTFORPERIL", 0.85);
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

double NordicTransitCurrencyRater::rateLevyByRoute(const NordicTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CURRENCY.LEVYBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCurrencyRater::rateCommission(const NordicTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CURRENCY.COMMISSION", 1.25);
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

}  // namespace qnm::pricing
