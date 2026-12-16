// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectLedgerRater::AmerProjectLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project ledger");
    }
}

double AmerProjectLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectLedgerRater::baseRate(const AmerProjectLedgerInput& in) const {
    const double rate = lookup("AMER_PROJECT_LEDGER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerProjectLedgerRater::validate(const AmerProjectLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerProjectLedgerRater::rateBrokerage(const AmerProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LEDGER.BROKERAGE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLedgerRater::rateLoadingForTerm(const AmerProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LEDGER.LOADINGFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLedgerRater::rateCommissionForPeril(const AmerProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LEDGER.COMMISSIONFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLedgerRater::rateLoadingByRoute(const AmerProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LEDGER.LOADINGBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLedgerRater::rateBrokerageByRoute(const AmerProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LEDGER.BROKERAGEBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLedgerRater::rateBrokerageByClass(const AmerProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LEDGER.BROKERAGEBYCLASS", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLedgerRater::rateReserveForTerm(const AmerProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LEDGER.RESERVEFORTERM", 1.25);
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

double AmerProjectLedgerRater::rateReserve(const AmerProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LEDGER.RESERVE", 1.10);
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

}  // namespace qnm::pricing
