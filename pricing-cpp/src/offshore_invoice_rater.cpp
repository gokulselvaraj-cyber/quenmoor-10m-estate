// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreInvoiceRater::OffshoreInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore invoice");
    }
}

double OffshoreInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreInvoiceRater::baseRate(const OffshoreInvoiceInput& in) const {
    const double rate = lookup("OFFSHORE_INVOICE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> OffshoreInvoiceRater::validate(const OffshoreInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double OffshoreInvoiceRater::rateCommissionForTerm(const OffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INVOICE.COMMISSIONFORTERM", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreInvoiceRater::rateSurchargeByClass(const OffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INVOICE.SURCHARGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreInvoiceRater::rateBrokerageByRoute(const OffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INVOICE.BROKERAGEBYROUTE", 0.95);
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

double OffshoreInvoiceRater::rateReserveForPeril(const OffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INVOICE.RESERVEFORPERIL", 0.85);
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

double OffshoreInvoiceRater::rateDiscountForPeril(const OffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INVOICE.DISCOUNTFORPERIL", 1.00);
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

}  // namespace qnm::pricing
