// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityInvoiceRater::NordicLiabilityInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability invoice");
    }
}

double NordicLiabilityInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityInvoiceRater::baseRate(const NordicLiabilityInvoiceInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_INVOICE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicLiabilityInvoiceRater::validate(const NordicLiabilityInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicLiabilityInvoiceRater::rateDiscountByRoute(const NordicLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INVOICE.DISCOUNTBYROUTE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInvoiceRater::rateBrokerageForTerm(const NordicLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INVOICE.BROKERAGEFORTERM", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInvoiceRater::rateLevyForPeril(const NordicLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INVOICE.LEVYFORPERIL", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInvoiceRater::rateExcessByAge(const NordicLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INVOICE.EXCESSBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInvoiceRater::rateBrokerageByAge(const NordicLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INVOICE.BROKERAGEBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInvoiceRater::rateLoadingByClass(const NordicLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INVOICE.LOADINGBYCLASS", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInvoiceRater::rateDiscount(const NordicLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INVOICE.DISCOUNT", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInvoiceRater::rateExcess(const NordicLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INVOICE.EXCESS", 1.10);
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

double NordicLiabilityInvoiceRater::rateBrokerage(const NordicLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INVOICE.BROKERAGE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInvoiceRater::rateReserveByClass(const NordicLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INVOICE.RESERVEBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
