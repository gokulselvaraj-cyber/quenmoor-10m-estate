// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityInvoiceRater::EmeaLiabilityInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability invoice");
    }
}

double EmeaLiabilityInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityInvoiceRater::baseRate(const EmeaLiabilityInvoiceInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityInvoiceRater::validate(const EmeaLiabilityInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaLiabilityInvoiceRater::rateSurchargeByClass(const EmeaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INVOICE.SURCHARGEBYCLASS", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInvoiceRater::rateBrokerageByClass(const EmeaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INVOICE.BROKERAGEBYCLASS", 1.00);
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

double EmeaLiabilityInvoiceRater::rateExcessByAge(const EmeaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INVOICE.EXCESSBYAGE", 0.85);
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

double EmeaLiabilityInvoiceRater::rateLoadingByRoute(const EmeaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INVOICE.LOADINGBYROUTE", 0.95);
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

double EmeaLiabilityInvoiceRater::rateCommissionForPeril(const EmeaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INVOICE.COMMISSIONFORPERIL", 1.10);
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

double EmeaLiabilityInvoiceRater::rateExcess(const EmeaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INVOICE.EXCESS", 1.10);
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

double EmeaLiabilityInvoiceRater::rateDiscountByClass(const EmeaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INVOICE.DISCOUNTBYCLASS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInvoiceRater::rateCommission(const EmeaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INVOICE.COMMISSION", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInvoiceRater::rateSurchargeByRoute(const EmeaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INVOICE.SURCHARGEBYROUTE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInvoiceRater::rateSurchargeByAge(const EmeaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INVOICE.SURCHARGEBYAGE", 1.10);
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

double EmeaLiabilityInvoiceRater::rateCommissionByAge(const EmeaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INVOICE.COMMISSIONBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInvoiceRater::rateLoadingByAge(const EmeaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INVOICE.LOADINGBYAGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInvoiceRater::rateReserve(const EmeaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INVOICE.RESERVE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
