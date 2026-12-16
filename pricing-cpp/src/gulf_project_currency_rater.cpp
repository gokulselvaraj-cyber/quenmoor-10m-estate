// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectCurrencyRater::GulfProjectCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project currency");
    }
}

double GulfProjectCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectCurrencyRater::baseRate(const GulfProjectCurrencyInput& in) const {
    const double rate = lookup("GULF_PROJECT_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfProjectCurrencyRater::validate(const GulfProjectCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double GulfProjectCurrencyRater::rateLoadingForTerm(const GulfProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CURRENCY.LOADINGFORTERM", 1.25);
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

double GulfProjectCurrencyRater::rateDiscountForPeril(const GulfProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CURRENCY.DISCOUNTFORPERIL", 0.95);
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

double GulfProjectCurrencyRater::rateLevyByAge(const GulfProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CURRENCY.LEVYBYAGE", 0.85);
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

double GulfProjectCurrencyRater::rateSurchargeForTerm(const GulfProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CURRENCY.SURCHARGEFORTERM", 0.85);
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

double GulfProjectCurrencyRater::rateLoadingByClass(const GulfProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CURRENCY.LOADINGBYCLASS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCurrencyRater::rateLoadingByAge(const GulfProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CURRENCY.LOADINGBYAGE", 1.00);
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

double GulfProjectCurrencyRater::rateCommissionByRoute(const GulfProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CURRENCY.COMMISSIONBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCurrencyRater::rateBrokerageByAge(const GulfProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CURRENCY.BROKERAGEBYAGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCurrencyRater::rateDiscountByRoute(const GulfProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CURRENCY.DISCOUNTBYROUTE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCurrencyRater::rateDiscountByAge(const GulfProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CURRENCY.DISCOUNTBYAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCurrencyRater::rateSurchargeByClass(const GulfProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CURRENCY.SURCHARGEBYCLASS", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCurrencyRater::rateReserveByRoute(const GulfProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CURRENCY.RESERVEBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCurrencyRater::rateDiscount(const GulfProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CURRENCY.DISCOUNT", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectCurrencyRater::rateLevyForPeril(const GulfProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CURRENCY.LEVYFORPERIL", 1.10);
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

}  // namespace qnm::pricing
