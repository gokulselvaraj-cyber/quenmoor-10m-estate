// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetLedgerRater::EmeaFleetLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet ledger");
    }
}

double EmeaFleetLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetLedgerRater::baseRate(const EmeaFleetLedgerInput& in) const {
    const double rate = lookup("EMEA_FLEET_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaFleetLedgerRater::validate(const EmeaFleetLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaFleetLedgerRater::rateBrokerageForTerm(const EmeaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LEDGER.BROKERAGEFORTERM", 0.85);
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

double EmeaFleetLedgerRater::rateLevyForPeril(const EmeaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LEDGER.LEVYFORPERIL", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetLedgerRater::rateExcessForPeril(const EmeaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LEDGER.EXCESSFORPERIL", 1.25);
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

double EmeaFleetLedgerRater::rateDiscountForTerm(const EmeaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LEDGER.DISCOUNTFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetLedgerRater::rateExcessByClass(const EmeaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LEDGER.EXCESSBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
