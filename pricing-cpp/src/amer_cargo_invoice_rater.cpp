// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoInvoiceRater::AmerCargoInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo invoice");
    }
}

double AmerCargoInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoInvoiceRater::baseRate(const AmerCargoInvoiceInput& in) const {
    const double rate = lookup("AMER_CARGO_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerCargoInvoiceRater::validate(const AmerCargoInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerCargoInvoiceRater::rateSurchargeByAge(const AmerCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INVOICE.SURCHARGEBYAGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInvoiceRater::rateLoadingByAge(const AmerCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INVOICE.LOADINGBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInvoiceRater::rateLevyByRoute(const AmerCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INVOICE.LEVYBYROUTE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInvoiceRater::rateReserveByClass(const AmerCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INVOICE.RESERVEBYCLASS", 0.85);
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

double AmerCargoInvoiceRater::rateLoadingByClass(const AmerCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INVOICE.LOADINGBYCLASS", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInvoiceRater::rateLevyForTerm(const AmerCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INVOICE.LEVYFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInvoiceRater::rateLevyByClass(const AmerCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INVOICE.LEVYBYCLASS", 1.10);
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

double AmerCargoInvoiceRater::rateCommission(const AmerCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INVOICE.COMMISSION", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInvoiceRater::rateLoading(const AmerCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INVOICE.LOADING", 1.10);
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

double AmerCargoInvoiceRater::rateReserveByRoute(const AmerCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INVOICE.RESERVEBYROUTE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInvoiceRater::rateLevyForPeril(const AmerCargoInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INVOICE.LEVYFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
