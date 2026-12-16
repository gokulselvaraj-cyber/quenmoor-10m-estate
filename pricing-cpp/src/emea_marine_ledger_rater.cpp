// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineLedgerRater::EmeaMarineLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine ledger");
    }
}

double EmeaMarineLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineLedgerRater::baseRate(const EmeaMarineLedgerInput& in) const {
    const double rate = lookup("EMEA_MARINE_LEDGER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaMarineLedgerRater::validate(const EmeaMarineLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaMarineLedgerRater::rateCommissionByClass(const EmeaMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LEDGER.COMMISSIONBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineLedgerRater::rateDiscountByRoute(const EmeaMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LEDGER.DISCOUNTBYROUTE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineLedgerRater::rateExcessByRoute(const EmeaMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LEDGER.EXCESSBYROUTE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineLedgerRater::rateBrokerageByClass(const EmeaMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LEDGER.BROKERAGEBYCLASS", 1.10);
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

double EmeaMarineLedgerRater::rateBrokerageForTerm(const EmeaMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LEDGER.BROKERAGEFORTERM", 0.85);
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

double EmeaMarineLedgerRater::rateDiscountForPeril(const EmeaMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LEDGER.DISCOUNTFORPERIL", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineLedgerRater::rateExcessByAge(const EmeaMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LEDGER.EXCESSBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineLedgerRater::rateSurchargeByAge(const EmeaMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LEDGER.SURCHARGEBYAGE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineLedgerRater::rateLoadingForPeril(const EmeaMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LEDGER.LOADINGFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineLedgerRater::rateLevyForTerm(const EmeaMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LEDGER.LEVYFORTERM", 0.85);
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

double EmeaMarineLedgerRater::rateReserveByRoute(const EmeaMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LEDGER.RESERVEBYROUTE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
