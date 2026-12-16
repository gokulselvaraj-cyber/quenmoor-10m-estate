// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoInvoiceRater::CargoInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo invoice");
    }
}

double CargoInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoInvoiceRater::baseRate(const CargoInvoiceInput& in) const {
    const double rate = lookup("CARGO_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> CargoInvoiceRater::validate(const CargoInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double CargoInvoiceRater::rateCommissionByRoute(const CargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INVOICE.COMMISSIONBYROUTE", 1.25);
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

double CargoInvoiceRater::rateReserveForPeril(const CargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INVOICE.RESERVEFORPERIL", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoInvoiceRater::rateReserveByClass(const CargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INVOICE.RESERVEBYCLASS", 0.85);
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

double CargoInvoiceRater::rateSurchargeByRoute(const CargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INVOICE.SURCHARGEBYROUTE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoInvoiceRater::rateDiscountForPeril(const CargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INVOICE.DISCOUNTFORPERIL", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoInvoiceRater::rateBrokerageByClass(const CargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INVOICE.BROKERAGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
