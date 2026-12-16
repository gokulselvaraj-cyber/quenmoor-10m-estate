// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreCurrencyRater::GulfOffshoreCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore currency");
    }
}

double GulfOffshoreCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreCurrencyRater::baseRate(const GulfOffshoreCurrencyInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfOffshoreCurrencyRater::validate(const GulfOffshoreCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfOffshoreCurrencyRater::rateBrokerage(const GulfOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CURRENCY.BROKERAGE", 1.00);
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

double GulfOffshoreCurrencyRater::rateCommissionByClass(const GulfOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CURRENCY.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCurrencyRater::rateCommissionByAge(const GulfOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CURRENCY.COMMISSIONBYAGE", 1.00);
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

double GulfOffshoreCurrencyRater::rateLevyByAge(const GulfOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CURRENCY.LEVYBYAGE", 0.95);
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

double GulfOffshoreCurrencyRater::rateDiscountForTerm(const GulfOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CURRENCY.DISCOUNTFORTERM", 1.25);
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

double GulfOffshoreCurrencyRater::rateExcessForPeril(const GulfOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CURRENCY.EXCESSFORPERIL", 0.85);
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

double GulfOffshoreCurrencyRater::rateExcessByAge(const GulfOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CURRENCY.EXCESSBYAGE", 1.25);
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

double GulfOffshoreCurrencyRater::rateExcessByRoute(const GulfOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CURRENCY.EXCESSBYROUTE", 1.10);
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

double GulfOffshoreCurrencyRater::rateReserveForPeril(const GulfOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CURRENCY.RESERVEFORPERIL", 1.10);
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

double GulfOffshoreCurrencyRater::rateLoadingByRoute(const GulfOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CURRENCY.LOADINGBYROUTE", 1.25);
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

double GulfOffshoreCurrencyRater::rateExcessForTerm(const GulfOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CURRENCY.EXCESSFORTERM", 1.25);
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

double GulfOffshoreCurrencyRater::rateLevyByClass(const GulfOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CURRENCY.LEVYBYCLASS", 0.85);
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

double GulfOffshoreCurrencyRater::rateSurchargeByRoute(const GulfOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CURRENCY.SURCHARGEBYROUTE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCurrencyRater::rateExcess(const GulfOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CURRENCY.EXCESS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
