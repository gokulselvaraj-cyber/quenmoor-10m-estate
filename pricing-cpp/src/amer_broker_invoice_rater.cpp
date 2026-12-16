// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerInvoiceRater::AmerBrokerInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker invoice");
    }
}

double AmerBrokerInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerInvoiceRater::baseRate(const AmerBrokerInvoiceInput& in) const {
    const double rate = lookup("AMER_BROKER_INVOICE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerBrokerInvoiceRater::validate(const AmerBrokerInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerBrokerInvoiceRater::rateSurchargeForPeril(const AmerBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INVOICE.SURCHARGEFORPERIL", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInvoiceRater::rateSurchargeByAge(const AmerBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INVOICE.SURCHARGEBYAGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInvoiceRater::rateLevyForPeril(const AmerBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INVOICE.LEVYFORPERIL", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInvoiceRater::rateReserve(const AmerBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INVOICE.RESERVE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInvoiceRater::rateExcessForTerm(const AmerBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INVOICE.EXCESSFORTERM", 0.95);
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

}  // namespace qnm::pricing
