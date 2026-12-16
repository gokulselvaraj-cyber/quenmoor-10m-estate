// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoCurrencyRater::NordicCargoCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo currency");
    }
}

double NordicCargoCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoCurrencyRater::baseRate(const NordicCargoCurrencyInput& in) const {
    const double rate = lookup("NORDIC_CARGO_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicCargoCurrencyRater::validate(const NordicCargoCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicCargoCurrencyRater::rateLevyByClass(const NordicCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CURRENCY.LEVYBYCLASS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCurrencyRater::rateLevy(const NordicCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CURRENCY.LEVY", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCurrencyRater::rateDiscountForTerm(const NordicCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CURRENCY.DISCOUNTFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCurrencyRater::rateCommissionForPeril(const NordicCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CURRENCY.COMMISSIONFORPERIL", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCurrencyRater::rateLoading(const NordicCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CURRENCY.LOADING", 1.00);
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

double NordicCargoCurrencyRater::rateReserveByRoute(const NordicCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CURRENCY.RESERVEBYROUTE", 1.10);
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

double NordicCargoCurrencyRater::rateExcessByAge(const NordicCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CURRENCY.EXCESSBYAGE", 1.10);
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

double NordicCargoCurrencyRater::rateBrokerageByRoute(const NordicCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CURRENCY.BROKERAGEBYROUTE", 0.95);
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

double NordicCargoCurrencyRater::rateReserveForTerm(const NordicCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CURRENCY.RESERVEFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCurrencyRater::rateExcessForPeril(const NordicCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CURRENCY.EXCESSFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCurrencyRater::rateSurchargeByRoute(const NordicCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CURRENCY.SURCHARGEBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCurrencyRater::rateReserveByAge(const NordicCargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CURRENCY.RESERVEBYAGE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
