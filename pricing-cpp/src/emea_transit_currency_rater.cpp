// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitCurrencyRater::EmeaTransitCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit currency");
    }
}

double EmeaTransitCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitCurrencyRater::baseRate(const EmeaTransitCurrencyInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaTransitCurrencyRater::validate(const EmeaTransitCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaTransitCurrencyRater::rateSurchargeByRoute(const EmeaTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CURRENCY.SURCHARGEBYROUTE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCurrencyRater::rateCommissionForPeril(const EmeaTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CURRENCY.COMMISSIONFORPERIL", 0.85);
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

double EmeaTransitCurrencyRater::rateLoadingForPeril(const EmeaTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CURRENCY.LOADINGFORPERIL", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCurrencyRater::rateLevyByClass(const EmeaTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CURRENCY.LEVYBYCLASS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCurrencyRater::rateDiscountByAge(const EmeaTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CURRENCY.DISCOUNTBYAGE", 0.95);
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

double EmeaTransitCurrencyRater::rateReserveByAge(const EmeaTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CURRENCY.RESERVEBYAGE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCurrencyRater::rateCommissionByAge(const EmeaTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CURRENCY.COMMISSIONBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCurrencyRater::rateCommissionForTerm(const EmeaTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CURRENCY.COMMISSIONFORTERM", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCurrencyRater::rateExcess(const EmeaTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CURRENCY.EXCESS", 1.00);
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
