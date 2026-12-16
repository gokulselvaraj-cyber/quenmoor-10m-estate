// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitInvoiceRater::IberiaTransitInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit invoice");
    }
}

double IberiaTransitInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitInvoiceRater::baseRate(const IberiaTransitInvoiceInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaTransitInvoiceRater::validate(const IberiaTransitInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaTransitInvoiceRater::rateCommissionForPeril(const IberiaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INVOICE.COMMISSIONFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitInvoiceRater::rateReserveByAge(const IberiaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INVOICE.RESERVEBYAGE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitInvoiceRater::rateLevyForTerm(const IberiaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INVOICE.LEVYFORTERM", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitInvoiceRater::rateDiscountByRoute(const IberiaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INVOICE.DISCOUNTBYROUTE", 1.25);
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

double IberiaTransitInvoiceRater::rateReserveByClass(const IberiaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INVOICE.RESERVEBYCLASS", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitInvoiceRater::rateCommissionForTerm(const IberiaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INVOICE.COMMISSIONFORTERM", 1.10);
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

double IberiaTransitInvoiceRater::rateLevyByClass(const IberiaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INVOICE.LEVYBYCLASS", 0.95);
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
