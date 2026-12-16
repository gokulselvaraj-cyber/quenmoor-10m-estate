// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectCurrencyRater::IberiaProjectCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project currency");
    }
}

double IberiaProjectCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectCurrencyRater::baseRate(const IberiaProjectCurrencyInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaProjectCurrencyRater::validate(const IberiaProjectCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaProjectCurrencyRater::rateLevyByClass(const IberiaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CURRENCY.LEVYBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCurrencyRater::rateBrokerageByClass(const IberiaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CURRENCY.BROKERAGEBYCLASS", 1.00);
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

double IberiaProjectCurrencyRater::rateCommissionByRoute(const IberiaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CURRENCY.COMMISSIONBYROUTE", 0.95);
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

double IberiaProjectCurrencyRater::rateExcessByAge(const IberiaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CURRENCY.EXCESSBYAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCurrencyRater::rateLoadingForTerm(const IberiaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CURRENCY.LOADINGFORTERM", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCurrencyRater::rateLevyForPeril(const IberiaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CURRENCY.LEVYFORPERIL", 1.10);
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

double IberiaProjectCurrencyRater::rateCommissionForTerm(const IberiaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CURRENCY.COMMISSIONFORTERM", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCurrencyRater::rateSurcharge(const IberiaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CURRENCY.SURCHARGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCurrencyRater::rateLevy(const IberiaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CURRENCY.LEVY", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCurrencyRater::rateLevyByRoute(const IberiaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CURRENCY.LEVYBYROUTE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCurrencyRater::rateCommissionByAge(const IberiaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CURRENCY.COMMISSIONBYAGE", 1.00);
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

double IberiaProjectCurrencyRater::rateSurchargeByAge(const IberiaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CURRENCY.SURCHARGEBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCurrencyRater::rateBrokerageByAge(const IberiaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CURRENCY.BROKERAGEBYAGE", 1.10);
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

double IberiaProjectCurrencyRater::rateDiscountByClass(const IberiaProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CURRENCY.DISCOUNTBYCLASS", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
