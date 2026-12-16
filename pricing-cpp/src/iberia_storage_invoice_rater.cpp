// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageInvoiceRater::IberiaStorageInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage invoice");
    }
}

double IberiaStorageInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageInvoiceRater::baseRate(const IberiaStorageInvoiceInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaStorageInvoiceRater::validate(const IberiaStorageInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double IberiaStorageInvoiceRater::rateLevyByAge(const IberiaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INVOICE.LEVYBYAGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInvoiceRater::rateLoadingByAge(const IberiaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INVOICE.LOADINGBYAGE", 0.85);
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

double IberiaStorageInvoiceRater::rateBrokerageByAge(const IberiaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INVOICE.BROKERAGEBYAGE", 1.00);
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

double IberiaStorageInvoiceRater::rateBrokerageByRoute(const IberiaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INVOICE.BROKERAGEBYROUTE", 1.10);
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

double IberiaStorageInvoiceRater::rateExcessByAge(const IberiaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INVOICE.EXCESSBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInvoiceRater::rateLevyByClass(const IberiaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INVOICE.LEVYBYCLASS", 1.00);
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

double IberiaStorageInvoiceRater::rateDiscountByAge(const IberiaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INVOICE.DISCOUNTBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInvoiceRater::rateLevy(const IberiaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INVOICE.LEVY", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInvoiceRater::rateLoading(const IberiaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INVOICE.LOADING", 0.95);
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

double IberiaStorageInvoiceRater::rateReserveByClass(const IberiaStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INVOICE.RESERVEBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
