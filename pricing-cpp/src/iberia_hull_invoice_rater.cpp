// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullInvoiceRater::IberiaHullInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull invoice");
    }
}

double IberiaHullInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullInvoiceRater::baseRate(const IberiaHullInvoiceInput& in) const {
    const double rate = lookup("IBERIA_HULL_INVOICE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaHullInvoiceRater::validate(const IberiaHullInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double IberiaHullInvoiceRater::rateBrokerageForTerm(const IberiaHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INVOICE.BROKERAGEFORTERM", 1.00);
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

double IberiaHullInvoiceRater::rateSurchargeByClass(const IberiaHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INVOICE.SURCHARGEBYCLASS", 0.85);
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

double IberiaHullInvoiceRater::rateCommissionForTerm(const IberiaHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INVOICE.COMMISSIONFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInvoiceRater::rateSurcharge(const IberiaHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INVOICE.SURCHARGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
