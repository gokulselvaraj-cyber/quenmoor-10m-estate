// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetInvoiceRater::NordicFleetInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet invoice");
    }
}

double NordicFleetInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetInvoiceRater::baseRate(const NordicFleetInvoiceInput& in) const {
    const double rate = lookup("NORDIC_FLEET_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicFleetInvoiceRater::validate(const NordicFleetInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicFleetInvoiceRater::rateExcessForTerm(const NordicFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INVOICE.EXCESSFORTERM", 1.00);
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

double NordicFleetInvoiceRater::rateCommissionForPeril(const NordicFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INVOICE.COMMISSIONFORPERIL", 1.25);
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

double NordicFleetInvoiceRater::rateLoadingByClass(const NordicFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INVOICE.LOADINGBYCLASS", 1.25);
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

double NordicFleetInvoiceRater::rateDiscountByClass(const NordicFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INVOICE.DISCOUNTBYCLASS", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetInvoiceRater::rateExcessByRoute(const NordicFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INVOICE.EXCESSBYROUTE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
