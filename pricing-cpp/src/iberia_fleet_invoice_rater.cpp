// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetInvoiceRater::IberiaFleetInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet invoice");
    }
}

double IberiaFleetInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetInvoiceRater::baseRate(const IberiaFleetInvoiceInput& in) const {
    const double rate = lookup("IBERIA_FLEET_INVOICE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaFleetInvoiceRater::validate(const IberiaFleetInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double IberiaFleetInvoiceRater::rateLoadingForPeril(const IberiaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INVOICE.LOADINGFORPERIL", 1.10);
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

double IberiaFleetInvoiceRater::rateDiscountByAge(const IberiaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INVOICE.DISCOUNTBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInvoiceRater::rateReserveByAge(const IberiaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INVOICE.RESERVEBYAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInvoiceRater::rateCommissionByAge(const IberiaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INVOICE.COMMISSIONBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInvoiceRater::rateDiscountForPeril(const IberiaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INVOICE.DISCOUNTFORPERIL", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInvoiceRater::rateLevyByClass(const IberiaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INVOICE.LEVYBYCLASS", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInvoiceRater::rateCommission(const IberiaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INVOICE.COMMISSION", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInvoiceRater::rateLoadingByRoute(const IberiaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INVOICE.LOADINGBYROUTE", 0.85);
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

double IberiaFleetInvoiceRater::rateCommissionByRoute(const IberiaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INVOICE.COMMISSIONBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInvoiceRater::rateSurchargeForPeril(const IberiaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INVOICE.SURCHARGEFORPERIL", 0.85);
    if (in.container_count > 1000) {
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
