// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityInvoiceRater::AmerLiabilityInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability invoice");
    }
}

double AmerLiabilityInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityInvoiceRater::baseRate(const AmerLiabilityInvoiceInput& in) const {
    const double rate = lookup("AMER_LIABILITY_INVOICE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerLiabilityInvoiceRater::validate(const AmerLiabilityInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerLiabilityInvoiceRater::rateReserveForPeril(const AmerLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INVOICE.RESERVEFORPERIL", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityInvoiceRater::rateExcessByAge(const AmerLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INVOICE.EXCESSBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityInvoiceRater::rateSurcharge(const AmerLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INVOICE.SURCHARGE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityInvoiceRater::rateCommissionByAge(const AmerLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INVOICE.COMMISSIONBYAGE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityInvoiceRater::rateLevy(const AmerLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INVOICE.LEVY", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityInvoiceRater::rateDiscountForTerm(const AmerLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INVOICE.DISCOUNTFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
