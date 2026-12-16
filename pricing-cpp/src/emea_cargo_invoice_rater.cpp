// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoInvoiceRater::EmeaCargoInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo invoice");
    }
}

double EmeaCargoInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoInvoiceRater::baseRate(const EmeaCargoInvoiceInput& in) const {
    const double rate = lookup("EMEA_CARGO_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaCargoInvoiceRater::validate(const EmeaCargoInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaCargoInvoiceRater::rateReserve(const EmeaCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INVOICE.RESERVE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInvoiceRater::rateSurchargeForTerm(const EmeaCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INVOICE.SURCHARGEFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInvoiceRater::rateLevyForPeril(const EmeaCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INVOICE.LEVYFORPERIL", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInvoiceRater::rateLoadingForTerm(const EmeaCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INVOICE.LOADINGFORTERM", 1.00);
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

double EmeaCargoInvoiceRater::rateCommissionForTerm(const EmeaCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INVOICE.COMMISSIONFORTERM", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInvoiceRater::rateReserveByAge(const EmeaCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INVOICE.RESERVEBYAGE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInvoiceRater::rateLevyByClass(const EmeaCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INVOICE.LEVYBYCLASS", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInvoiceRater::rateLoadingForPeril(const EmeaCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INVOICE.LOADINGFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInvoiceRater::rateSurchargeForPeril(const EmeaCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INVOICE.SURCHARGEFORPERIL", 1.25);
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

}  // namespace qnm::pricing
