// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_offshore_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicOffshoreInvoiceRater::NordicOffshoreInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic offshore invoice");
    }
}

double NordicOffshoreInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicOffshoreInvoiceRater::baseRate(const NordicOffshoreInvoiceInput& in) const {
    const double rate = lookup("NORDIC_OFFSHORE_INVOICE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicOffshoreInvoiceRater::validate(const NordicOffshoreInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicOffshoreInvoiceRater::rateLoadingByAge(const NordicOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_INVOICE.LOADINGBYAGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreInvoiceRater::rateSurchargeForPeril(const NordicOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_INVOICE.SURCHARGEFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreInvoiceRater::rateSurchargeByClass(const NordicOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_INVOICE.SURCHARGEBYCLASS", 1.25);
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

double NordicOffshoreInvoiceRater::rateCommissionForTerm(const NordicOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_INVOICE.COMMISSIONFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreInvoiceRater::rateReserveByRoute(const NordicOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_INVOICE.RESERVEBYROUTE", 1.25);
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

double NordicOffshoreInvoiceRater::rateLevyForTerm(const NordicOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_INVOICE.LEVYFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreInvoiceRater::rateReserveForTerm(const NordicOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_INVOICE.RESERVEFORTERM", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
