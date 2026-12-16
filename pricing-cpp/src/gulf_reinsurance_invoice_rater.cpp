// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceInvoiceRater::GulfReinsuranceInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance invoice");
    }
}

double GulfReinsuranceInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceInvoiceRater::baseRate(const GulfReinsuranceInvoiceInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfReinsuranceInvoiceRater::validate(const GulfReinsuranceInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfReinsuranceInvoiceRater::rateExcessByClass(const GulfReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INVOICE.EXCESSBYCLASS", 1.00);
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

double GulfReinsuranceInvoiceRater::rateBrokerage(const GulfReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INVOICE.BROKERAGE", 0.95);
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

double GulfReinsuranceInvoiceRater::rateLevyByRoute(const GulfReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INVOICE.LEVYBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceInvoiceRater::rateLoadingByAge(const GulfReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INVOICE.LOADINGBYAGE", 0.95);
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

double GulfReinsuranceInvoiceRater::rateLoadingForPeril(const GulfReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INVOICE.LOADINGFORPERIL", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceInvoiceRater::rateReserveForPeril(const GulfReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INVOICE.RESERVEFORPERIL", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
