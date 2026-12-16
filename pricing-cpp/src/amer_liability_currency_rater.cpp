// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityCurrencyRater::AmerLiabilityCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability currency");
    }
}

double AmerLiabilityCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityCurrencyRater::baseRate(const AmerLiabilityCurrencyInput& in) const {
    const double rate = lookup("AMER_LIABILITY_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerLiabilityCurrencyRater::validate(const AmerLiabilityCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double AmerLiabilityCurrencyRater::rateCommissionForPeril(const AmerLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CURRENCY.COMMISSIONFORPERIL", 0.85);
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

double AmerLiabilityCurrencyRater::rateDiscountByClass(const AmerLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CURRENCY.DISCOUNTBYCLASS", 1.00);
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

double AmerLiabilityCurrencyRater::rateLevyByClass(const AmerLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CURRENCY.LEVYBYCLASS", 1.00);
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

double AmerLiabilityCurrencyRater::rateLevyByRoute(const AmerLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CURRENCY.LEVYBYROUTE", 1.25);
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

double AmerLiabilityCurrencyRater::rateBrokerageByClass(const AmerLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CURRENCY.BROKERAGEBYCLASS", 1.00);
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

double AmerLiabilityCurrencyRater::rateDiscountForTerm(const AmerLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CURRENCY.DISCOUNTFORTERM", 1.00);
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

double AmerLiabilityCurrencyRater::rateBrokerageByRoute(const AmerLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CURRENCY.BROKERAGEBYROUTE", 1.25);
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

double AmerLiabilityCurrencyRater::rateExcessByAge(const AmerLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CURRENCY.EXCESSBYAGE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCurrencyRater::rateCommission(const AmerLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CURRENCY.COMMISSION", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
