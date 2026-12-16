// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageInvoiceRater::AmerStorageInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage invoice");
    }
}

double AmerStorageInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageInvoiceRater::baseRate(const AmerStorageInvoiceInput& in) const {
    const double rate = lookup("AMER_STORAGE_INVOICE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerStorageInvoiceRater::validate(const AmerStorageInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerStorageInvoiceRater::rateBrokerageForPeril(const AmerStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INVOICE.BROKERAGEFORPERIL", 1.00);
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

double AmerStorageInvoiceRater::rateReserveByClass(const AmerStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INVOICE.RESERVEBYCLASS", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageInvoiceRater::rateReserveByAge(const AmerStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INVOICE.RESERVEBYAGE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageInvoiceRater::rateBrokerageForTerm(const AmerStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INVOICE.BROKERAGEFORTERM", 0.85);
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

}  // namespace qnm::pricing
