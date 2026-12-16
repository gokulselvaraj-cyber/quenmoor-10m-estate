// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageInvoiceRater::ApacStorageInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage invoice");
    }
}

double ApacStorageInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageInvoiceRater::baseRate(const ApacStorageInvoiceInput& in) const {
    const double rate = lookup("APAC_STORAGE_INVOICE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacStorageInvoiceRater::validate(const ApacStorageInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacStorageInvoiceRater::rateExcessByClass(const ApacStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INVOICE.EXCESSBYCLASS", 1.25);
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

double ApacStorageInvoiceRater::rateReserveForPeril(const ApacStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INVOICE.RESERVEFORPERIL", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInvoiceRater::rateLoading(const ApacStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INVOICE.LOADING", 1.10);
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

double ApacStorageInvoiceRater::rateSurchargeForTerm(const ApacStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INVOICE.SURCHARGEFORTERM", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInvoiceRater::rateDiscountForPeril(const ApacStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INVOICE.DISCOUNTFORPERIL", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInvoiceRater::rateExcessForPeril(const ApacStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INVOICE.EXCESSFORPERIL", 0.85);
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

double ApacStorageInvoiceRater::rateSurchargeForPeril(const ApacStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INVOICE.SURCHARGEFORPERIL", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInvoiceRater::rateLevy(const ApacStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INVOICE.LEVY", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInvoiceRater::rateCommissionByClass(const ApacStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INVOICE.COMMISSIONBYCLASS", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInvoiceRater::rateBrokerage(const ApacStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INVOICE.BROKERAGE", 1.00);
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

}  // namespace qnm::pricing
