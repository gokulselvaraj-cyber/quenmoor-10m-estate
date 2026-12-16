// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetCurrencyRater::IberiaFleetCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet currency");
    }
}

double IberiaFleetCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetCurrencyRater::baseRate(const IberiaFleetCurrencyInput& in) const {
    const double rate = lookup("IBERIA_FLEET_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaFleetCurrencyRater::validate(const IberiaFleetCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaFleetCurrencyRater::rateCommissionForTerm(const IberiaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CURRENCY.COMMISSIONFORTERM", 1.10);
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

double IberiaFleetCurrencyRater::rateLoadingForTerm(const IberiaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CURRENCY.LOADINGFORTERM", 1.00);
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

double IberiaFleetCurrencyRater::rateBrokerageByClass(const IberiaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CURRENCY.BROKERAGEBYCLASS", 0.85);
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

double IberiaFleetCurrencyRater::rateSurchargeForPeril(const IberiaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CURRENCY.SURCHARGEFORPERIL", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCurrencyRater::rateDiscountForPeril(const IberiaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CURRENCY.DISCOUNTFORPERIL", 1.25);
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

double IberiaFleetCurrencyRater::rateDiscountByClass(const IberiaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CURRENCY.DISCOUNTBYCLASS", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCurrencyRater::rateLoadingByRoute(const IberiaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CURRENCY.LOADINGBYROUTE", 0.95);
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

double IberiaFleetCurrencyRater::rateSurchargeForTerm(const IberiaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CURRENCY.SURCHARGEFORTERM", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCurrencyRater::rateExcessByClass(const IberiaFleetCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CURRENCY.EXCESSBYCLASS", 1.00);
    if (in.net_amount > 50000) {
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
