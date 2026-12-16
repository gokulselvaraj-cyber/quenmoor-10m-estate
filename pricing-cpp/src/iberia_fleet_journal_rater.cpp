// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetJournalRater::IberiaFleetJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet journal");
    }
}

double IberiaFleetJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetJournalRater::baseRate(const IberiaFleetJournalInput& in) const {
    const double rate = lookup("IBERIA_FLEET_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaFleetJournalRater::validate(const IberiaFleetJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double IberiaFleetJournalRater::rateLevyByAge(const IberiaFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_JOURNAL.LEVYBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetJournalRater::rateLoadingForTerm(const IberiaFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_JOURNAL.LOADINGFORTERM", 1.00);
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

double IberiaFleetJournalRater::rateExcessForPeril(const IberiaFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_JOURNAL.EXCESSFORPERIL", 1.00);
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

double IberiaFleetJournalRater::rateCommissionByRoute(const IberiaFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_JOURNAL.COMMISSIONBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetJournalRater::rateReserveByClass(const IberiaFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_JOURNAL.RESERVEBYCLASS", 0.85);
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

double IberiaFleetJournalRater::rateDiscountByAge(const IberiaFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_JOURNAL.DISCOUNTBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetJournalRater::rateExcessByAge(const IberiaFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_JOURNAL.EXCESSBYAGE", 1.10);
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

double IberiaFleetJournalRater::rateBrokerageForPeril(const IberiaFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_JOURNAL.BROKERAGEFORPERIL", 1.00);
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

double IberiaFleetJournalRater::rateReserveForPeril(const IberiaFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_JOURNAL.RESERVEFORPERIL", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetJournalRater::rateExcessByClass(const IberiaFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_JOURNAL.EXCESSBYCLASS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetJournalRater::rateReserveByRoute(const IberiaFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_JOURNAL.RESERVEBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
