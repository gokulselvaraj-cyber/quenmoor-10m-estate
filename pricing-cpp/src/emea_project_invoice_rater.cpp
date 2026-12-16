// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectInvoiceRater::EmeaProjectInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project invoice");
    }
}

double EmeaProjectInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectInvoiceRater::baseRate(const EmeaProjectInvoiceInput& in) const {
    const double rate = lookup("EMEA_PROJECT_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaProjectInvoiceRater::validate(const EmeaProjectInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaProjectInvoiceRater::rateLevy(const EmeaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INVOICE.LEVY", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInvoiceRater::rateExcessByAge(const EmeaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INVOICE.EXCESSBYAGE", 0.85);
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

double EmeaProjectInvoiceRater::rateSurchargeForPeril(const EmeaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INVOICE.SURCHARGEFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInvoiceRater::rateReserveByClass(const EmeaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INVOICE.RESERVEBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInvoiceRater::rateLevyByRoute(const EmeaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INVOICE.LEVYBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInvoiceRater::rateSurchargeByAge(const EmeaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INVOICE.SURCHARGEBYAGE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInvoiceRater::rateExcessForPeril(const EmeaProjectInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INVOICE.EXCESSFORPERIL", 1.00);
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

}  // namespace qnm::pricing
