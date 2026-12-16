// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineJournalRater::MarineJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine journal");
    }
}

double MarineJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineJournalRater::baseRate(const MarineJournalInput& in) const {
    const double rate = lookup("MARINE_JOURNAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> MarineJournalRater::validate(const MarineJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double MarineJournalRater::rateBrokerageForTerm(const MarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_JOURNAL.BROKERAGEFORTERM", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineJournalRater::rateExcessByRoute(const MarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_JOURNAL.EXCESSBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineJournalRater::rateBrokerageForPeril(const MarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_JOURNAL.BROKERAGEFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineJournalRater::rateLoadingByAge(const MarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_JOURNAL.LOADINGBYAGE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineJournalRater::rateReserveForPeril(const MarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_JOURNAL.RESERVEFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineJournalRater::rateSurcharge(const MarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_JOURNAL.SURCHARGE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineJournalRater::rateCommissionForTerm(const MarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_JOURNAL.COMMISSIONFORTERM", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineJournalRater::rateLevyForTerm(const MarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_JOURNAL.LEVYFORTERM", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
