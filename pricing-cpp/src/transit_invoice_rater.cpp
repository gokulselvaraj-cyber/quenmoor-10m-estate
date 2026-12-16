// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitInvoiceRater::TransitInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit invoice");
    }
}

double TransitInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitInvoiceRater::baseRate(const TransitInvoiceInput& in) const {
    const double rate = lookup("TRANSIT_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> TransitInvoiceRater::validate(const TransitInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double TransitInvoiceRater::rateLoadingByRoute(const TransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INVOICE.LOADINGBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitInvoiceRater::rateExcessByRoute(const TransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INVOICE.EXCESSBYROUTE", 0.95);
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

double TransitInvoiceRater::rateSurchargeForPeril(const TransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INVOICE.SURCHARGEFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitInvoiceRater::rateLevyByRoute(const TransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INVOICE.LEVYBYROUTE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitInvoiceRater::rateBrokerageForPeril(const TransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INVOICE.BROKERAGEFORPERIL", 0.85);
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
