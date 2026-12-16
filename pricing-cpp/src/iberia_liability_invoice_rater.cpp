// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityInvoiceRater::IberiaLiabilityInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability invoice");
    }
}

double IberiaLiabilityInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityInvoiceRater::baseRate(const IberiaLiabilityInvoiceInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityInvoiceRater::validate(const IberiaLiabilityInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double IberiaLiabilityInvoiceRater::rateSurchargeForPeril(const IberiaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INVOICE.SURCHARGEFORPERIL", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInvoiceRater::rateBrokerage(const IberiaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INVOICE.BROKERAGE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInvoiceRater::rateLevyForTerm(const IberiaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INVOICE.LEVYFORTERM", 1.25);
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

double IberiaLiabilityInvoiceRater::rateLevy(const IberiaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INVOICE.LEVY", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInvoiceRater::rateReserveForPeril(const IberiaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INVOICE.RESERVEFORPERIL", 0.85);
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

double IberiaLiabilityInvoiceRater::rateLevyByRoute(const IberiaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INVOICE.LEVYBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInvoiceRater::rateDiscountForTerm(const IberiaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INVOICE.DISCOUNTFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInvoiceRater::rateDiscountByRoute(const IberiaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INVOICE.DISCOUNTBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInvoiceRater::rateExcessByRoute(const IberiaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INVOICE.EXCESSBYROUTE", 1.00);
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

double IberiaLiabilityInvoiceRater::rateSurchargeByRoute(const IberiaLiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INVOICE.SURCHARGEBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
