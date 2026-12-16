// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineInvoiceRater::ApacMarineInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine invoice");
    }
}

double ApacMarineInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineInvoiceRater::baseRate(const ApacMarineInvoiceInput& in) const {
    const double rate = lookup("APAC_MARINE_INVOICE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacMarineInvoiceRater::validate(const ApacMarineInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacMarineInvoiceRater::rateBrokerageByRoute(const ApacMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INVOICE.BROKERAGEBYROUTE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInvoiceRater::rateReserveByRoute(const ApacMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INVOICE.RESERVEBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInvoiceRater::rateSurchargeByAge(const ApacMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INVOICE.SURCHARGEBYAGE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInvoiceRater::rateReserveByClass(const ApacMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INVOICE.RESERVEBYCLASS", 1.10);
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

double ApacMarineInvoiceRater::rateBrokerageByAge(const ApacMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INVOICE.BROKERAGEBYAGE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInvoiceRater::rateLoadingByRoute(const ApacMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INVOICE.LOADINGBYROUTE", 0.95);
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

double ApacMarineInvoiceRater::rateDiscountByRoute(const ApacMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INVOICE.DISCOUNTBYROUTE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
