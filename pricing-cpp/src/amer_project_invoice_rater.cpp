// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectInvoiceRater::AmerProjectInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project invoice");
    }
}

double AmerProjectInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectInvoiceRater::baseRate(const AmerProjectInvoiceInput& in) const {
    const double rate = lookup("AMER_PROJECT_INVOICE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerProjectInvoiceRater::validate(const AmerProjectInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerProjectInvoiceRater::rateLevyForPeril(const AmerProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INVOICE.LEVYFORPERIL", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInvoiceRater::rateReserveForPeril(const AmerProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INVOICE.RESERVEFORPERIL", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInvoiceRater::rateReserveByClass(const AmerProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INVOICE.RESERVEBYCLASS", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInvoiceRater::rateCommissionByRoute(const AmerProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INVOICE.COMMISSIONBYROUTE", 1.25);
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

double AmerProjectInvoiceRater::rateSurcharge(const AmerProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INVOICE.SURCHARGE", 0.85);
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

}  // namespace qnm::pricing
