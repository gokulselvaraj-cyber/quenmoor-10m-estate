// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullInvoiceRater::AmerHullInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull invoice");
    }
}

double AmerHullInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullInvoiceRater::baseRate(const AmerHullInvoiceInput& in) const {
    const double rate = lookup("AMER_HULL_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerHullInvoiceRater::validate(const AmerHullInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerHullInvoiceRater::rateBrokerageForPeril(const AmerHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INVOICE.BROKERAGEFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInvoiceRater::rateExcessForTerm(const AmerHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INVOICE.EXCESSFORTERM", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInvoiceRater::rateCommissionByClass(const AmerHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INVOICE.COMMISSIONBYCLASS", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInvoiceRater::rateBrokerageByClass(const AmerHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INVOICE.BROKERAGEBYCLASS", 0.85);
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

double AmerHullInvoiceRater::rateDiscountForTerm(const AmerHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INVOICE.DISCOUNTFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInvoiceRater::rateLoadingByClass(const AmerHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INVOICE.LOADINGBYCLASS", 1.00);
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

double AmerHullInvoiceRater::rateDiscount(const AmerHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INVOICE.DISCOUNT", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInvoiceRater::rateBrokerageByRoute(const AmerHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INVOICE.BROKERAGEBYROUTE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInvoiceRater::rateExcessByAge(const AmerHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INVOICE.EXCESSBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInvoiceRater::rateCommission(const AmerHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INVOICE.COMMISSION", 1.10);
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

double AmerHullInvoiceRater::rateBrokerageForTerm(const AmerHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INVOICE.BROKERAGEFORTERM", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
