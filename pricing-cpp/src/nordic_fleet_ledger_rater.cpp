// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetLedgerRater::NordicFleetLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet ledger");
    }
}

double NordicFleetLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetLedgerRater::baseRate(const NordicFleetLedgerInput& in) const {
    const double rate = lookup("NORDIC_FLEET_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicFleetLedgerRater::validate(const NordicFleetLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicFleetLedgerRater::rateLevyByClass(const NordicFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LEDGER.LEVYBYCLASS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLedgerRater::rateLevyByAge(const NordicFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LEDGER.LEVYBYAGE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLedgerRater::rateBrokerageForPeril(const NordicFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LEDGER.BROKERAGEFORPERIL", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLedgerRater::rateSurchargeByAge(const NordicFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LEDGER.SURCHARGEBYAGE", 1.10);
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

double NordicFleetLedgerRater::rateLoadingForTerm(const NordicFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LEDGER.LOADINGFORTERM", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLedgerRater::rateBrokerageByAge(const NordicFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LEDGER.BROKERAGEBYAGE", 1.10);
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

double NordicFleetLedgerRater::rateReserveByClass(const NordicFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LEDGER.RESERVEBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLedgerRater::rateBrokerageByRoute(const NordicFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LEDGER.BROKERAGEBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLedgerRater::rateSurchargeForPeril(const NordicFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LEDGER.SURCHARGEFORPERIL", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLedgerRater::rateBrokerage(const NordicFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LEDGER.BROKERAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLedgerRater::rateExcessByRoute(const NordicFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LEDGER.EXCESSBYROUTE", 1.00);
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

}  // namespace qnm::pricing
