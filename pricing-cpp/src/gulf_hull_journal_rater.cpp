// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullJournalRater::GulfHullJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull journal");
    }
}

double GulfHullJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullJournalRater::baseRate(const GulfHullJournalInput& in) const {
    const double rate = lookup("GULF_HULL_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfHullJournalRater::validate(const GulfHullJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double GulfHullJournalRater::rateExcessByRoute(const GulfHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_JOURNAL.EXCESSBYROUTE", 1.10);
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

double GulfHullJournalRater::rateReserveForTerm(const GulfHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_JOURNAL.RESERVEFORTERM", 1.10);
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

double GulfHullJournalRater::rateSurcharge(const GulfHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_JOURNAL.SURCHARGE", 1.00);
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

double GulfHullJournalRater::rateSurchargeByClass(const GulfHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_JOURNAL.SURCHARGEBYCLASS", 1.25);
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

double GulfHullJournalRater::rateBrokerageByAge(const GulfHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_JOURNAL.BROKERAGEBYAGE", 1.10);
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

double GulfHullJournalRater::rateDiscountForPeril(const GulfHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_JOURNAL.DISCOUNTFORPERIL", 1.10);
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

double GulfHullJournalRater::rateLoadingByAge(const GulfHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_JOURNAL.LOADINGBYAGE", 1.00);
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

double GulfHullJournalRater::rateLevyForPeril(const GulfHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_JOURNAL.LEVYFORPERIL", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullJournalRater::rateExcess(const GulfHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_JOURNAL.EXCESS", 1.00);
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

double GulfHullJournalRater::rateLoading(const GulfHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_JOURNAL.LOADING", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullJournalRater::rateLevyForTerm(const GulfHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_JOURNAL.LEVYFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullJournalRater::rateExcessForTerm(const GulfHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_JOURNAL.EXCESSFORTERM", 0.95);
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

double GulfHullJournalRater::rateExcessForPeril(const GulfHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_JOURNAL.EXCESSFORPERIL", 1.10);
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

double GulfHullJournalRater::rateBrokerageByClass(const GulfHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_JOURNAL.BROKERAGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
