// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetInvoiceRater::GulfFleetInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet invoice");
    }
}

double GulfFleetInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetInvoiceRater::baseRate(const GulfFleetInvoiceInput& in) const {
    const double rate = lookup("GULF_FLEET_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfFleetInvoiceRater::validate(const GulfFleetInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double GulfFleetInvoiceRater::rateDiscountByRoute(const GulfFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INVOICE.DISCOUNTBYROUTE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetInvoiceRater::rateExcessByClass(const GulfFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INVOICE.EXCESSBYCLASS", 0.95);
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

double GulfFleetInvoiceRater::rateReserveByAge(const GulfFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INVOICE.RESERVEBYAGE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetInvoiceRater::rateLevyForTerm(const GulfFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INVOICE.LEVYFORTERM", 0.85);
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

double GulfFleetInvoiceRater::rateReserveByClass(const GulfFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INVOICE.RESERVEBYCLASS", 0.95);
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

double GulfFleetInvoiceRater::rateLoading(const GulfFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INVOICE.LOADING", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetInvoiceRater::rateDiscount(const GulfFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INVOICE.DISCOUNT", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetInvoiceRater::rateExcessByRoute(const GulfFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INVOICE.EXCESSBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetInvoiceRater::rateCommissionByRoute(const GulfFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INVOICE.COMMISSIONBYROUTE", 1.10);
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

double GulfFleetInvoiceRater::rateLevyByClass(const GulfFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INVOICE.LEVYBYCLASS", 1.10);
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

double GulfFleetInvoiceRater::rateDiscountForTerm(const GulfFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INVOICE.DISCOUNTFORTERM", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
