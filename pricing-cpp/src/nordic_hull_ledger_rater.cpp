// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullLedgerRater::NordicHullLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull ledger");
    }
}

double NordicHullLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullLedgerRater::baseRate(const NordicHullLedgerInput& in) const {
    const double rate = lookup("NORDIC_HULL_LEDGER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicHullLedgerRater::validate(const NordicHullLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicHullLedgerRater::rateExcessByAge(const NordicHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LEDGER.EXCESSBYAGE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullLedgerRater::rateSurchargeForPeril(const NordicHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LEDGER.SURCHARGEFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullLedgerRater::rateSurchargeByRoute(const NordicHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LEDGER.SURCHARGEBYROUTE", 1.10);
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

double NordicHullLedgerRater::rateCommissionByClass(const NordicHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LEDGER.COMMISSIONBYCLASS", 0.95);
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

double NordicHullLedgerRater::rateExcess(const NordicHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LEDGER.EXCESS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullLedgerRater::rateLevyByAge(const NordicHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LEDGER.LEVYBYAGE", 0.95);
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

double NordicHullLedgerRater::rateSurchargeByClass(const NordicHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LEDGER.SURCHARGEBYCLASS", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullLedgerRater::rateDiscountByClass(const NordicHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LEDGER.DISCOUNTBYCLASS", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullLedgerRater::rateLevy(const NordicHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_LEDGER.LEVY", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
