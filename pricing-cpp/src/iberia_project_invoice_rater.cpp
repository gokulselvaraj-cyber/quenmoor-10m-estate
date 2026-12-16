// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectInvoiceRater::IberiaProjectInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project invoice");
    }
}

double IberiaProjectInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectInvoiceRater::baseRate(const IberiaProjectInvoiceInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaProjectInvoiceRater::validate(const IberiaProjectInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaProjectInvoiceRater::rateReserveForPeril(const IberiaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INVOICE.RESERVEFORPERIL", 1.25);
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

double IberiaProjectInvoiceRater::rateDiscountByRoute(const IberiaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INVOICE.DISCOUNTBYROUTE", 1.00);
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

double IberiaProjectInvoiceRater::rateExcessByAge(const IberiaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INVOICE.EXCESSBYAGE", 1.25);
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

double IberiaProjectInvoiceRater::rateReserveByClass(const IberiaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INVOICE.RESERVEBYCLASS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInvoiceRater::rateBrokerageByAge(const IberiaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INVOICE.BROKERAGEBYAGE", 1.00);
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

double IberiaProjectInvoiceRater::rateLoadingByClass(const IberiaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INVOICE.LOADINGBYCLASS", 1.00);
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

double IberiaProjectInvoiceRater::rateSurchargeForPeril(const IberiaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INVOICE.SURCHARGEFORPERIL", 1.25);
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

double IberiaProjectInvoiceRater::rateSurcharge(const IberiaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INVOICE.SURCHARGE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInvoiceRater::rateLoadingByRoute(const IberiaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INVOICE.LOADINGBYROUTE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInvoiceRater::rateReserveForTerm(const IberiaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INVOICE.RESERVEFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
