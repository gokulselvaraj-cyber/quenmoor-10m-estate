// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetLedgerRater::FleetLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet ledger");
    }
}

double FleetLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetLedgerRater::baseRate(const FleetLedgerInput& in) const {
    const double rate = lookup("FLEET_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> FleetLedgerRater::validate(const FleetLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double FleetLedgerRater::rateBrokerageByRoute(const FleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LEDGER.BROKERAGEBYROUTE", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLedgerRater::rateDiscountByAge(const FleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LEDGER.DISCOUNTBYAGE", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLedgerRater::rateCommissionForPeril(const FleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LEDGER.COMMISSIONFORPERIL", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLedgerRater::rateReserveByAge(const FleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LEDGER.RESERVEBYAGE", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLedgerRater::rateCommission(const FleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LEDGER.COMMISSION", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLedgerRater::rateSurchargeByAge(const FleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LEDGER.SURCHARGEBYAGE", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLedgerRater::rateReserve(const FleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LEDGER.RESERVE", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLedgerRater::rateExcess(const FleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LEDGER.EXCESS", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLedgerRater::rateExcessForTerm(const FleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LEDGER.EXCESSFORTERM", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLedgerRater::rateCommissionByRoute(const FleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LEDGER.COMMISSIONBYROUTE", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLedgerRater::rateLoadingForTerm(const FleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LEDGER.LOADINGFORTERM", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLedgerRater::rateDiscountForTerm(const FleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LEDGER.DISCOUNTFORTERM", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLedgerRater::rateExcessByClass(const FleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LEDGER.EXCESSBYCLASS", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLedgerRater::rateSurchargeForTerm(const FleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LEDGER.SURCHARGEFORTERM", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
