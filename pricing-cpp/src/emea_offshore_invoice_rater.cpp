// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreInvoiceRater::EmeaOffshoreInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore invoice");
    }
}

double EmeaOffshoreInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreInvoiceRater::baseRate(const EmeaOffshoreInvoiceInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaOffshoreInvoiceRater::validate(const EmeaOffshoreInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaOffshoreInvoiceRater::rateSurchargeByRoute(const EmeaOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INVOICE.SURCHARGEBYROUTE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreInvoiceRater::rateReserveByRoute(const EmeaOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INVOICE.RESERVEBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreInvoiceRater::rateExcessByRoute(const EmeaOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INVOICE.EXCESSBYROUTE", 0.95);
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

double EmeaOffshoreInvoiceRater::rateBrokerageByAge(const EmeaOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INVOICE.BROKERAGEBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreInvoiceRater::rateReserveForPeril(const EmeaOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INVOICE.RESERVEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
