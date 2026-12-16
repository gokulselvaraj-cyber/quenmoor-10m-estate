// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectLedgerRater::NordicProjectLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project ledger");
    }
}

double NordicProjectLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectLedgerRater::baseRate(const NordicProjectLedgerInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicProjectLedgerRater::validate(const NordicProjectLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicProjectLedgerRater::rateSurchargeForPeril(const NordicProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LEDGER.SURCHARGEFORPERIL", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLedgerRater::rateReserveForTerm(const NordicProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LEDGER.RESERVEFORTERM", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLedgerRater::rateLevyByRoute(const NordicProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LEDGER.LEVYBYROUTE", 0.85);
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

double NordicProjectLedgerRater::rateSurchargeForTerm(const NordicProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LEDGER.SURCHARGEFORTERM", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLedgerRater::rateLoadingByRoute(const NordicProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LEDGER.LOADINGBYROUTE", 1.25);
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

double NordicProjectLedgerRater::rateReserve(const NordicProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LEDGER.RESERVE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLedgerRater::rateLevyForTerm(const NordicProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LEDGER.LEVYFORTERM", 1.00);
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

}  // namespace qnm::pricing
