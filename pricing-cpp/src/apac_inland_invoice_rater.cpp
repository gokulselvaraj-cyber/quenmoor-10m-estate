// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandInvoiceRater::ApacInlandInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland invoice");
    }
}

double ApacInlandInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandInvoiceRater::baseRate(const ApacInlandInvoiceInput& in) const {
    const double rate = lookup("APAC_INLAND_INVOICE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacInlandInvoiceRater::validate(const ApacInlandInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacInlandInvoiceRater::rateLevyForTerm(const ApacInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INVOICE.LEVYFORTERM", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInvoiceRater::rateDiscountByAge(const ApacInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INVOICE.DISCOUNTBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInvoiceRater::rateCommissionByRoute(const ApacInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INVOICE.COMMISSIONBYROUTE", 1.10);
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

double ApacInlandInvoiceRater::rateLoadingByClass(const ApacInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INVOICE.LOADINGBYCLASS", 1.00);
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

double ApacInlandInvoiceRater::rateCommissionForPeril(const ApacInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INVOICE.COMMISSIONFORPERIL", 1.00);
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

double ApacInlandInvoiceRater::rateExcessByClass(const ApacInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INVOICE.EXCESSBYCLASS", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInvoiceRater::rateLevyByAge(const ApacInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INVOICE.LEVYBYAGE", 0.95);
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

double ApacInlandInvoiceRater::rateExcessByAge(const ApacInlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INVOICE.EXCESSBYAGE", 0.95);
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
