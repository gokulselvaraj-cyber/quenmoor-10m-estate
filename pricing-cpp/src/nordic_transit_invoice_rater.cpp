// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitInvoiceRater::NordicTransitInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit invoice");
    }
}

double NordicTransitInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitInvoiceRater::baseRate(const NordicTransitInvoiceInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicTransitInvoiceRater::validate(const NordicTransitInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicTransitInvoiceRater::rateLevyForTerm(const NordicTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INVOICE.LEVYFORTERM", 1.10);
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

double NordicTransitInvoiceRater::rateCommissionForPeril(const NordicTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INVOICE.COMMISSIONFORPERIL", 0.85);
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

double NordicTransitInvoiceRater::rateCommission(const NordicTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INVOICE.COMMISSION", 1.00);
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

double NordicTransitInvoiceRater::rateSurchargeByRoute(const NordicTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INVOICE.SURCHARGEBYROUTE", 1.00);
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

double NordicTransitInvoiceRater::rateExcessByAge(const NordicTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INVOICE.EXCESSBYAGE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitInvoiceRater::rateDiscountForTerm(const NordicTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INVOICE.DISCOUNTFORTERM", 1.00);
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

double NordicTransitInvoiceRater::rateSurchargeForTerm(const NordicTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INVOICE.SURCHARGEFORTERM", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
