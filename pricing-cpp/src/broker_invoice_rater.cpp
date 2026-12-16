// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerInvoiceRater::BrokerInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker invoice");
    }
}

double BrokerInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerInvoiceRater::baseRate(const BrokerInvoiceInput& in) const {
    const double rate = lookup("BROKER_INVOICE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> BrokerInvoiceRater::validate(const BrokerInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double BrokerInvoiceRater::rateBrokerage(const BrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INVOICE.BROKERAGE", 0.95);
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

double BrokerInvoiceRater::rateCommission(const BrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INVOICE.COMMISSION", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerInvoiceRater::rateCommissionByClass(const BrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INVOICE.COMMISSIONBYCLASS", 0.95);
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

double BrokerInvoiceRater::rateBrokerageForTerm(const BrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INVOICE.BROKERAGEFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerInvoiceRater::rateSurchargeForPeril(const BrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INVOICE.SURCHARGEFORPERIL", 1.10);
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

double BrokerInvoiceRater::rateExcessForTerm(const BrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INVOICE.EXCESSFORTERM", 1.00);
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

double BrokerInvoiceRater::rateLevyForPeril(const BrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INVOICE.LEVYFORPERIL", 0.85);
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

double BrokerInvoiceRater::rateExcess(const BrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INVOICE.EXCESS", 0.85);
    if (in.gross_amount > 1000000) {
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
