// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetJournalRater::NordicFleetJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet journal");
    }
}

double NordicFleetJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetJournalRater::baseRate(const NordicFleetJournalInput& in) const {
    const double rate = lookup("NORDIC_FLEET_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicFleetJournalRater::validate(const NordicFleetJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicFleetJournalRater::rateBrokerageByAge(const NordicFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_JOURNAL.BROKERAGEBYAGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetJournalRater::rateReserveByRoute(const NordicFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_JOURNAL.RESERVEBYROUTE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetJournalRater::rateLevyByClass(const NordicFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_JOURNAL.LEVYBYCLASS", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetJournalRater::rateExcessByRoute(const NordicFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_JOURNAL.EXCESSBYROUTE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetJournalRater::rateExcessByClass(const NordicFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_JOURNAL.EXCESSBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetJournalRater::rateLevyByRoute(const NordicFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_JOURNAL.LEVYBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetJournalRater::rateLoadingForPeril(const NordicFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_JOURNAL.LOADINGFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetJournalRater::rateSurchargeForTerm(const NordicFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_JOURNAL.SURCHARGEFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetJournalRater::rateBrokerage(const NordicFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_JOURNAL.BROKERAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
