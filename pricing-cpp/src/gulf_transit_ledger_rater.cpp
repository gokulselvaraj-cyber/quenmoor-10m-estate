// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitLedgerRater::GulfTransitLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit ledger");
    }
}

double GulfTransitLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitLedgerRater::baseRate(const GulfTransitLedgerInput& in) const {
    const double rate = lookup("GULF_TRANSIT_LEDGER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfTransitLedgerRater::validate(const GulfTransitLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double GulfTransitLedgerRater::rateLevyByClass(const GulfTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_LEDGER.LEVYBYCLASS", 1.10);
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

double GulfTransitLedgerRater::rateLevyForPeril(const GulfTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_LEDGER.LEVYFORPERIL", 1.00);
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

double GulfTransitLedgerRater::rateBrokerageForPeril(const GulfTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_LEDGER.BROKERAGEFORPERIL", 0.85);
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

double GulfTransitLedgerRater::rateSurchargeForPeril(const GulfTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_LEDGER.SURCHARGEFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
