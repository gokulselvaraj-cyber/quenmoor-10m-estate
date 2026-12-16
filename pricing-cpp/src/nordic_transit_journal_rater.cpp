// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitJournalRater::NordicTransitJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit journal");
    }
}

double NordicTransitJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitJournalRater::baseRate(const NordicTransitJournalInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicTransitJournalRater::validate(const NordicTransitJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicTransitJournalRater::rateBrokerageByRoute(const NordicTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_JOURNAL.BROKERAGEBYROUTE", 0.95);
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

double NordicTransitJournalRater::rateExcessByAge(const NordicTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_JOURNAL.EXCESSBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitJournalRater::rateDiscountForPeril(const NordicTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_JOURNAL.DISCOUNTFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitJournalRater::rateLevyByRoute(const NordicTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_JOURNAL.LEVYBYROUTE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitJournalRater::rateLoadingByRoute(const NordicTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_JOURNAL.LOADINGBYROUTE", 1.00);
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

double NordicTransitJournalRater::rateLoadingForPeril(const NordicTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_JOURNAL.LOADINGFORPERIL", 0.85);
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

double NordicTransitJournalRater::rateSurchargeForPeril(const NordicTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_JOURNAL.SURCHARGEFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitJournalRater::rateExcessForPeril(const NordicTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_JOURNAL.EXCESSFORPERIL", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitJournalRater::rateLevyByClass(const NordicTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_JOURNAL.LEVYBYCLASS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitJournalRater::rateBrokerageForTerm(const NordicTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_JOURNAL.BROKERAGEFORTERM", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
