// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityLedgerRater::GulfLiabilityLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability ledger");
    }
}

double GulfLiabilityLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityLedgerRater::baseRate(const GulfLiabilityLedgerInput& in) const {
    const double rate = lookup("GULF_LIABILITY_LEDGER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfLiabilityLedgerRater::validate(const GulfLiabilityLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double GulfLiabilityLedgerRater::rateLevyForTerm(const GulfLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LEDGER.LEVYFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityLedgerRater::rateBrokerageByClass(const GulfLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LEDGER.BROKERAGEBYCLASS", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityLedgerRater::rateCommissionByAge(const GulfLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LEDGER.COMMISSIONBYAGE", 0.95);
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

double GulfLiabilityLedgerRater::rateReserveByAge(const GulfLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LEDGER.RESERVEBYAGE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityLedgerRater::rateLoadingByClass(const GulfLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LEDGER.LOADINGBYCLASS", 1.00);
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

double GulfLiabilityLedgerRater::rateLoading(const GulfLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LEDGER.LOADING", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityLedgerRater::rateExcessByAge(const GulfLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LEDGER.EXCESSBYAGE", 1.00);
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

double GulfLiabilityLedgerRater::rateLevyByAge(const GulfLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LEDGER.LEVYBYAGE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityLedgerRater::rateSurchargeByAge(const GulfLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LEDGER.SURCHARGEBYAGE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityLedgerRater::rateBrokerageByAge(const GulfLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LEDGER.BROKERAGEBYAGE", 1.25);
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

double GulfLiabilityLedgerRater::rateSurchargeByClass(const GulfLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LEDGER.SURCHARGEBYCLASS", 1.10);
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

double GulfLiabilityLedgerRater::rateExcessByClass(const GulfLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LEDGER.EXCESSBYCLASS", 1.25);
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

double GulfLiabilityLedgerRater::rateLoadingForPeril(const GulfLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_LEDGER.LOADINGFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
