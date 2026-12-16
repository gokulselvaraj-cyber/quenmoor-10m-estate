// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineJournalRater::NordicMarineJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine journal");
    }
}

double NordicMarineJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineJournalRater::baseRate(const NordicMarineJournalInput& in) const {
    const double rate = lookup("NORDIC_MARINE_JOURNAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicMarineJournalRater::validate(const NordicMarineJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicMarineJournalRater::rateLoadingForTerm(const NordicMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_JOURNAL.LOADINGFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineJournalRater::rateReserveByAge(const NordicMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_JOURNAL.RESERVEBYAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineJournalRater::rateSurcharge(const NordicMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_JOURNAL.SURCHARGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineJournalRater::rateSurchargeByRoute(const NordicMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_JOURNAL.SURCHARGEBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineJournalRater::rateCommission(const NordicMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_JOURNAL.COMMISSION", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineJournalRater::rateBrokerage(const NordicMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_JOURNAL.BROKERAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineJournalRater::rateExcessForPeril(const NordicMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_JOURNAL.EXCESSFORPERIL", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineJournalRater::rateCommissionByClass(const NordicMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_JOURNAL.COMMISSIONBYCLASS", 1.25);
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

double NordicMarineJournalRater::rateDiscountForTerm(const NordicMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_JOURNAL.DISCOUNTFORTERM", 1.10);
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

double NordicMarineJournalRater::rateLoadingByClass(const NordicMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_JOURNAL.LOADINGBYCLASS", 1.10);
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

double NordicMarineJournalRater::rateLevyByRoute(const NordicMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_JOURNAL.LEVYBYROUTE", 1.10);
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

double NordicMarineJournalRater::rateBrokerageByAge(const NordicMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_JOURNAL.BROKERAGEBYAGE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
