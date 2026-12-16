// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandLedgerRater::NordicInlandLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland ledger");
    }
}

double NordicInlandLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandLedgerRater::baseRate(const NordicInlandLedgerInput& in) const {
    const double rate = lookup("NORDIC_INLAND_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicInlandLedgerRater::validate(const NordicInlandLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicInlandLedgerRater::rateLoadingByClass(const NordicInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LEDGER.LOADINGBYCLASS", 0.95);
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

double NordicInlandLedgerRater::rateCommissionForPeril(const NordicInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LEDGER.COMMISSIONFORPERIL", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLedgerRater::rateReserveForPeril(const NordicInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LEDGER.RESERVEFORPERIL", 0.95);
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

double NordicInlandLedgerRater::rateCommission(const NordicInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LEDGER.COMMISSION", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLedgerRater::rateDiscountForPeril(const NordicInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LEDGER.DISCOUNTFORPERIL", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLedgerRater::rateBrokerageForPeril(const NordicInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LEDGER.BROKERAGEFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLedgerRater::rateDiscountForTerm(const NordicInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LEDGER.DISCOUNTFORTERM", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLedgerRater::rateLoadingForTerm(const NordicInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LEDGER.LOADINGFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLedgerRater::rateLevyForTerm(const NordicInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LEDGER.LEVYFORTERM", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLedgerRater::rateBrokerageByClass(const NordicInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LEDGER.BROKERAGEBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLedgerRater::rateBrokerageByAge(const NordicInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LEDGER.BROKERAGEBYAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandLedgerRater::rateSurchargeByClass(const NordicInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_LEDGER.SURCHARGEBYCLASS", 1.10);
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
