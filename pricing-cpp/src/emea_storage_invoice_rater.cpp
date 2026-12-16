// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageInvoiceRater::EmeaStorageInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage invoice");
    }
}

double EmeaStorageInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageInvoiceRater::baseRate(const EmeaStorageInvoiceInput& in) const {
    const double rate = lookup("EMEA_STORAGE_INVOICE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaStorageInvoiceRater::validate(const EmeaStorageInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaStorageInvoiceRater::rateExcess(const EmeaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INVOICE.EXCESS", 1.10);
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

double EmeaStorageInvoiceRater::rateReserve(const EmeaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INVOICE.RESERVE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageInvoiceRater::rateBrokerageByClass(const EmeaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INVOICE.BROKERAGEBYCLASS", 0.85);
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

double EmeaStorageInvoiceRater::rateExcessForPeril(const EmeaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INVOICE.EXCESSFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageInvoiceRater::rateBrokerageForPeril(const EmeaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INVOICE.BROKERAGEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
