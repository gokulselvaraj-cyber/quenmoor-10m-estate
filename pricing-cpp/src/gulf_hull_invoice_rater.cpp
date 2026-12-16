// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullInvoiceRater::GulfHullInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull invoice");
    }
}

double GulfHullInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullInvoiceRater::baseRate(const GulfHullInvoiceInput& in) const {
    const double rate = lookup("GULF_HULL_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfHullInvoiceRater::validate(const GulfHullInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double GulfHullInvoiceRater::rateSurchargeForTerm(const GulfHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INVOICE.SURCHARGEFORTERM", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullInvoiceRater::rateReserveByClass(const GulfHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INVOICE.RESERVEBYCLASS", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullInvoiceRater::rateSurcharge(const GulfHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INVOICE.SURCHARGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullInvoiceRater::rateDiscountForPeril(const GulfHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INVOICE.DISCOUNTFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullInvoiceRater::rateDiscountByRoute(const GulfHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INVOICE.DISCOUNTBYROUTE", 0.85);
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

double GulfHullInvoiceRater::rateBrokerageByRoute(const GulfHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INVOICE.BROKERAGEBYROUTE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullInvoiceRater::rateLevyByRoute(const GulfHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INVOICE.LEVYBYROUTE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullInvoiceRater::rateLevyForPeril(const GulfHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INVOICE.LEVYFORPERIL", 1.10);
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

double GulfHullInvoiceRater::rateExcessByClass(const GulfHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INVOICE.EXCESSBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullInvoiceRater::rateDiscountForTerm(const GulfHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INVOICE.DISCOUNTFORTERM", 1.10);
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

double GulfHullInvoiceRater::rateExcessForTerm(const GulfHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INVOICE.EXCESSFORTERM", 0.85);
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

double GulfHullInvoiceRater::rateLevyByAge(const GulfHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INVOICE.LEVYBYAGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullInvoiceRater::rateCommissionForTerm(const GulfHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INVOICE.COMMISSIONFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullInvoiceRater::rateLevy(const GulfHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INVOICE.LEVY", 1.25);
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

}  // namespace qnm::pricing
