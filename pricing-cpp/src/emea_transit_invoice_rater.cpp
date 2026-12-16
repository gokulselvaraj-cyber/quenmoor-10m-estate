// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitInvoiceRater::EmeaTransitInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit invoice");
    }
}

double EmeaTransitInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitInvoiceRater::baseRate(const EmeaTransitInvoiceInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_INVOICE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaTransitInvoiceRater::validate(const EmeaTransitInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaTransitInvoiceRater::rateLoadingByClass(const EmeaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INVOICE.LOADINGBYCLASS", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInvoiceRater::rateDiscountByClass(const EmeaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INVOICE.DISCOUNTBYCLASS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInvoiceRater::rateLevy(const EmeaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INVOICE.LEVY", 0.95);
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

double EmeaTransitInvoiceRater::rateLoadingByRoute(const EmeaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INVOICE.LOADINGBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInvoiceRater::rateDiscountByAge(const EmeaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INVOICE.DISCOUNTBYAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInvoiceRater::rateDiscount(const EmeaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INVOICE.DISCOUNT", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInvoiceRater::rateSurchargeByRoute(const EmeaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INVOICE.SURCHARGEBYROUTE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInvoiceRater::rateSurchargeForTerm(const EmeaTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INVOICE.SURCHARGEFORTERM", 1.00);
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

}  // namespace qnm::pricing
