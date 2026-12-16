// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetInvoiceRater::FleetInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet invoice");
    }
}

double FleetInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetInvoiceRater::baseRate(const FleetInvoiceInput& in) const {
    const double rate = lookup("FLEET_INVOICE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> FleetInvoiceRater::validate(const FleetInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double FleetInvoiceRater::rateExcessByAge(const FleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INVOICE.EXCESSBYAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInvoiceRater::rateExcessForPeril(const FleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INVOICE.EXCESSFORPERIL", 1.10);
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

double FleetInvoiceRater::rateDiscountForPeril(const FleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INVOICE.DISCOUNTFORPERIL", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInvoiceRater::rateLoadingForTerm(const FleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INVOICE.LOADINGFORTERM", 0.85);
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

double FleetInvoiceRater::rateSurchargeByRoute(const FleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INVOICE.SURCHARGEBYROUTE", 0.85);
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

double FleetInvoiceRater::rateCommissionByRoute(const FleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INVOICE.COMMISSIONBYROUTE", 1.25);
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

double FleetInvoiceRater::rateBrokerage(const FleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INVOICE.BROKERAGE", 0.85);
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

double FleetInvoiceRater::rateCommission(const FleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INVOICE.COMMISSION", 1.25);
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

double FleetInvoiceRater::rateReserveByClass(const FleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INVOICE.RESERVEBYCLASS", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInvoiceRater::rateLoadingByAge(const FleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INVOICE.LOADINGBYAGE", 1.10);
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

double FleetInvoiceRater::rateCommissionForPeril(const FleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INVOICE.COMMISSIONFORPERIL", 1.00);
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

}  // namespace qnm::pricing
