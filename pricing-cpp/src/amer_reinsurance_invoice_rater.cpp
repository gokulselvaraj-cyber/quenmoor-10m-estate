// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceInvoiceRater::AmerReinsuranceInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance invoice");
    }
}

double AmerReinsuranceInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceInvoiceRater::baseRate(const AmerReinsuranceInvoiceInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerReinsuranceInvoiceRater::validate(const AmerReinsuranceInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerReinsuranceInvoiceRater::rateLoading(const AmerReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INVOICE.LOADING", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInvoiceRater::rateExcessForPeril(const AmerReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INVOICE.EXCESSFORPERIL", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInvoiceRater::rateLevyForTerm(const AmerReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INVOICE.LEVYFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInvoiceRater::rateSurchargeByRoute(const AmerReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INVOICE.SURCHARGEBYROUTE", 1.25);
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

double AmerReinsuranceInvoiceRater::rateLoadingForPeril(const AmerReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INVOICE.LOADINGFORPERIL", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInvoiceRater::rateCommission(const AmerReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INVOICE.COMMISSION", 1.00);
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

double AmerReinsuranceInvoiceRater::rateLevyByClass(const AmerReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INVOICE.LEVYBYCLASS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
