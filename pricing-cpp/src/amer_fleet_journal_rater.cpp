// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetJournalRater::AmerFleetJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet journal");
    }
}

double AmerFleetJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetJournalRater::baseRate(const AmerFleetJournalInput& in) const {
    const double rate = lookup("AMER_FLEET_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerFleetJournalRater::validate(const AmerFleetJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerFleetJournalRater::rateCommissionByClass(const AmerFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_JOURNAL.COMMISSIONBYCLASS", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetJournalRater::rateBrokerage(const AmerFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_JOURNAL.BROKERAGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetJournalRater::rateDiscountForTerm(const AmerFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_JOURNAL.DISCOUNTFORTERM", 0.95);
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

double AmerFleetJournalRater::rateExcessForPeril(const AmerFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_JOURNAL.EXCESSFORPERIL", 1.10);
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

double AmerFleetJournalRater::rateCommissionByRoute(const AmerFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_JOURNAL.COMMISSIONBYROUTE", 1.10);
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

double AmerFleetJournalRater::rateBrokerageByClass(const AmerFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_JOURNAL.BROKERAGEBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetJournalRater::rateReserveForTerm(const AmerFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_JOURNAL.RESERVEFORTERM", 1.25);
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

double AmerFleetJournalRater::rateCommission(const AmerFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_JOURNAL.COMMISSION", 0.95);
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

double AmerFleetJournalRater::rateExcessByRoute(const AmerFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_JOURNAL.EXCESSBYROUTE", 0.95);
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

double AmerFleetJournalRater::rateLevyByClass(const AmerFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_JOURNAL.LEVYBYCLASS", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetJournalRater::rateLoadingForPeril(const AmerFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_JOURNAL.LOADINGFORPERIL", 1.25);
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

double AmerFleetJournalRater::rateReserveByAge(const AmerFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_JOURNAL.RESERVEBYAGE", 0.95);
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

double AmerFleetJournalRater::rateCommissionForTerm(const AmerFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_JOURNAL.COMMISSIONFORTERM", 0.95);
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
