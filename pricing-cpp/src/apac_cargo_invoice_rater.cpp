// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoInvoiceRater::ApacCargoInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo invoice");
    }
}

double ApacCargoInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoInvoiceRater::baseRate(const ApacCargoInvoiceInput& in) const {
    const double rate = lookup("APAC_CARGO_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacCargoInvoiceRater::validate(const ApacCargoInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacCargoInvoiceRater::rateLoadingForTerm(const ApacCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INVOICE.LOADINGFORTERM", 0.85);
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

double ApacCargoInvoiceRater::rateSurchargeByRoute(const ApacCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INVOICE.SURCHARGEBYROUTE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoInvoiceRater::rateReserveByAge(const ApacCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INVOICE.RESERVEBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoInvoiceRater::rateLevy(const ApacCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INVOICE.LEVY", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoInvoiceRater::rateDiscountForTerm(const ApacCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INVOICE.DISCOUNTFORTERM", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoInvoiceRater::rateExcess(const ApacCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INVOICE.EXCESS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoInvoiceRater::rateCommissionForPeril(const ApacCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INVOICE.COMMISSIONFORPERIL", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoInvoiceRater::rateDiscountByRoute(const ApacCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INVOICE.DISCOUNTBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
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
