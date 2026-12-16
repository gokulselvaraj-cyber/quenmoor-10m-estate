// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityInvoiceRater::GulfLiabilityInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability invoice");
    }
}

double GulfLiabilityInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityInvoiceRater::baseRate(const GulfLiabilityInvoiceInput& in) const {
    const double rate = lookup("GULF_LIABILITY_INVOICE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfLiabilityInvoiceRater::validate(const GulfLiabilityInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfLiabilityInvoiceRater::rateSurchargeByRoute(const GulfLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_INVOICE.SURCHARGEBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityInvoiceRater::rateLevy(const GulfLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_INVOICE.LEVY", 0.95);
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

double GulfLiabilityInvoiceRater::rateExcessForPeril(const GulfLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_INVOICE.EXCESSFORPERIL", 1.00);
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

double GulfLiabilityInvoiceRater::rateSurcharge(const GulfLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_INVOICE.SURCHARGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityInvoiceRater::rateDiscountByRoute(const GulfLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_INVOICE.DISCOUNTBYROUTE", 1.10);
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

}  // namespace qnm::pricing
