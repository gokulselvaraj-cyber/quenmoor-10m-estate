// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityJournalRater::AmerLiabilityJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability journal");
    }
}

double AmerLiabilityJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityJournalRater::baseRate(const AmerLiabilityJournalInput& in) const {
    const double rate = lookup("AMER_LIABILITY_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerLiabilityJournalRater::validate(const AmerLiabilityJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerLiabilityJournalRater::rateDiscountByRoute(const AmerLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_JOURNAL.DISCOUNTBYROUTE", 0.85);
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

double AmerLiabilityJournalRater::rateReserve(const AmerLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_JOURNAL.RESERVE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityJournalRater::rateSurchargeForTerm(const AmerLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_JOURNAL.SURCHARGEFORTERM", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityJournalRater::rateBrokerage(const AmerLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_JOURNAL.BROKERAGE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityJournalRater::rateDiscountForPeril(const AmerLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_JOURNAL.DISCOUNTFORPERIL", 1.25);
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

double AmerLiabilityJournalRater::rateReserveByClass(const AmerLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_JOURNAL.RESERVEBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
