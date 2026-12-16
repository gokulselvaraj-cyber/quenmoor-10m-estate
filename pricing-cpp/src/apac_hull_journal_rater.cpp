// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullJournalRater::ApacHullJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull journal");
    }
}

double ApacHullJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullJournalRater::baseRate(const ApacHullJournalInput& in) const {
    const double rate = lookup("APAC_HULL_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacHullJournalRater::validate(const ApacHullJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacHullJournalRater::rateExcessByClass(const ApacHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_JOURNAL.EXCESSBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullJournalRater::rateSurchargeByRoute(const ApacHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_JOURNAL.SURCHARGEBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullJournalRater::rateExcessByRoute(const ApacHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_JOURNAL.EXCESSBYROUTE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullJournalRater::rateExcessForPeril(const ApacHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_JOURNAL.EXCESSFORPERIL", 0.95);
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

double ApacHullJournalRater::rateReserveForPeril(const ApacHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_JOURNAL.RESERVEFORPERIL", 1.10);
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

double ApacHullJournalRater::rateSurchargeByClass(const ApacHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_JOURNAL.SURCHARGEBYCLASS", 0.95);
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

double ApacHullJournalRater::rateLevyByRoute(const ApacHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_JOURNAL.LEVYBYROUTE", 0.95);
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

double ApacHullJournalRater::rateLevy(const ApacHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_JOURNAL.LEVY", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullJournalRater::rateExcess(const ApacHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_JOURNAL.EXCESS", 1.10);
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

double ApacHullJournalRater::rateLevyForPeril(const ApacHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_JOURNAL.LEVYFORPERIL", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullJournalRater::rateLoadingForTerm(const ApacHullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_JOURNAL.LOADINGFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
