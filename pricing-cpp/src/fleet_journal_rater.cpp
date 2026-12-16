// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetJournalRater::FleetJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet journal");
    }
}

double FleetJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetJournalRater::baseRate(const FleetJournalInput& in) const {
    const double rate = lookup("FLEET_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> FleetJournalRater::validate(const FleetJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double FleetJournalRater::rateCommissionByClass(const FleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_JOURNAL.COMMISSIONBYCLASS", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetJournalRater::rateLevy(const FleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_JOURNAL.LEVY", 0.95);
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

double FleetJournalRater::rateReserveForTerm(const FleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_JOURNAL.RESERVEFORTERM", 0.85);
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

double FleetJournalRater::rateLoadingForTerm(const FleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_JOURNAL.LOADINGFORTERM", 1.00);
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

double FleetJournalRater::rateDiscountByAge(const FleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_JOURNAL.DISCOUNTBYAGE", 0.85);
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

double FleetJournalRater::rateExcess(const FleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_JOURNAL.EXCESS", 0.95);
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

double FleetJournalRater::rateBrokerageForTerm(const FleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_JOURNAL.BROKERAGEFORTERM", 0.95);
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

double FleetJournalRater::rateCommissionForPeril(const FleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_JOURNAL.COMMISSIONFORPERIL", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetJournalRater::rateExcessByAge(const FleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_JOURNAL.EXCESSBYAGE", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetJournalRater::rateLevyByAge(const FleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_JOURNAL.LEVYBYAGE", 1.00);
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

}  // namespace qnm::pricing
