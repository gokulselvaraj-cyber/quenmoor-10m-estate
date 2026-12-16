// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityInvoiceRater::ApacLiabilityInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability invoice");
    }
}

double ApacLiabilityInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityInvoiceRater::baseRate(const ApacLiabilityInvoiceInput& in) const {
    const double rate = lookup("APAC_LIABILITY_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacLiabilityInvoiceRater::validate(const ApacLiabilityInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacLiabilityInvoiceRater::rateLoadingByClass(const ApacLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INVOICE.LOADINGBYCLASS", 1.00);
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

double ApacLiabilityInvoiceRater::rateSurchargeByRoute(const ApacLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INVOICE.SURCHARGEBYROUTE", 1.00);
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

double ApacLiabilityInvoiceRater::rateReserveByRoute(const ApacLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INVOICE.RESERVEBYROUTE", 1.00);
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

double ApacLiabilityInvoiceRater::rateCommissionForPeril(const ApacLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INVOICE.COMMISSIONFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInvoiceRater::rateSurchargeByAge(const ApacLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INVOICE.SURCHARGEBYAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInvoiceRater::rateReserve(const ApacLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INVOICE.RESERVE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInvoiceRater::rateLoadingByRoute(const ApacLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INVOICE.LOADINGBYROUTE", 1.00);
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

double ApacLiabilityInvoiceRater::rateDiscountForTerm(const ApacLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INVOICE.DISCOUNTFORTERM", 1.10);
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

double ApacLiabilityInvoiceRater::rateLevyForPeril(const ApacLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INVOICE.LEVYFORPERIL", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInvoiceRater::rateExcessForPeril(const ApacLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INVOICE.EXCESSFORPERIL", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInvoiceRater::rateLoadingForPeril(const ApacLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INVOICE.LOADINGFORPERIL", 1.00);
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
