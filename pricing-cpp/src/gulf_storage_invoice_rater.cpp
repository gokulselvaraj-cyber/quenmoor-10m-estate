// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageInvoiceRater::GulfStorageInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage invoice");
    }
}

double GulfStorageInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageInvoiceRater::baseRate(const GulfStorageInvoiceInput& in) const {
    const double rate = lookup("GULF_STORAGE_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfStorageInvoiceRater::validate(const GulfStorageInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfStorageInvoiceRater::rateDiscount(const GulfStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_INVOICE.DISCOUNT", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageInvoiceRater::rateLevyByRoute(const GulfStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_INVOICE.LEVYBYROUTE", 0.95);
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

double GulfStorageInvoiceRater::rateLoadingForTerm(const GulfStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_INVOICE.LOADINGFORTERM", 0.85);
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

double GulfStorageInvoiceRater::rateLoadingByClass(const GulfStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_INVOICE.LOADINGBYCLASS", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageInvoiceRater::rateSurchargeByClass(const GulfStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_INVOICE.SURCHARGEBYCLASS", 1.10);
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

double GulfStorageInvoiceRater::rateCommissionByClass(const GulfStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_INVOICE.COMMISSIONBYCLASS", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageInvoiceRater::rateReserveByRoute(const GulfStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_INVOICE.RESERVEBYROUTE", 1.25);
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

double GulfStorageInvoiceRater::rateLoading(const GulfStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_INVOICE.LOADING", 1.25);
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

}  // namespace qnm::pricing
