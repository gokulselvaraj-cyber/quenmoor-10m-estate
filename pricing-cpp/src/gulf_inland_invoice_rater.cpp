// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandInvoiceRater::GulfInlandInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland invoice");
    }
}

double GulfInlandInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandInvoiceRater::baseRate(const GulfInlandInvoiceInput& in) const {
    const double rate = lookup("GULF_INLAND_INVOICE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfInlandInvoiceRater::validate(const GulfInlandInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double GulfInlandInvoiceRater::rateExcessForTerm(const GulfInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INVOICE.EXCESSFORTERM", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInvoiceRater::rateLevyByRoute(const GulfInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INVOICE.LEVYBYROUTE", 1.00);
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

double GulfInlandInvoiceRater::rateBrokerage(const GulfInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INVOICE.BROKERAGE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInvoiceRater::rateLoadingForTerm(const GulfInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INVOICE.LOADINGFORTERM", 1.25);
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

double GulfInlandInvoiceRater::rateDiscountForTerm(const GulfInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INVOICE.DISCOUNTFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInvoiceRater::rateDiscountByClass(const GulfInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INVOICE.DISCOUNTBYCLASS", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInvoiceRater::rateBrokerageByClass(const GulfInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INVOICE.BROKERAGEBYCLASS", 0.85);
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

double GulfInlandInvoiceRater::rateLevyByAge(const GulfInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INVOICE.LEVYBYAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
