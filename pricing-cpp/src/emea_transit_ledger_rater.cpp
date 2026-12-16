// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitLedgerRater::EmeaTransitLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit ledger");
    }
}

double EmeaTransitLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitLedgerRater::baseRate(const EmeaTransitLedgerInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaTransitLedgerRater::validate(const EmeaTransitLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaTransitLedgerRater::rateCommissionByRoute(const EmeaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LEDGER.COMMISSIONBYROUTE", 0.95);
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

double EmeaTransitLedgerRater::rateReserveByAge(const EmeaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LEDGER.RESERVEBYAGE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitLedgerRater::rateBrokerageByRoute(const EmeaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LEDGER.BROKERAGEBYROUTE", 0.85);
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

double EmeaTransitLedgerRater::rateExcessForPeril(const EmeaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LEDGER.EXCESSFORPERIL", 0.95);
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

double EmeaTransitLedgerRater::rateDiscountByClass(const EmeaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LEDGER.DISCOUNTBYCLASS", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitLedgerRater::rateDiscountByAge(const EmeaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LEDGER.DISCOUNTBYAGE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitLedgerRater::rateExcessByClass(const EmeaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LEDGER.EXCESSBYCLASS", 0.95);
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

double EmeaTransitLedgerRater::rateSurchargeForTerm(const EmeaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LEDGER.SURCHARGEFORTERM", 1.10);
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

double EmeaTransitLedgerRater::rateBrokerageByClass(const EmeaTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_LEDGER.BROKERAGEBYCLASS", 1.25);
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
