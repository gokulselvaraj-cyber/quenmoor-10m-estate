// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitJournalRater::TransitJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit journal");
    }
}

double TransitJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitJournalRater::baseRate(const TransitJournalInput& in) const {
    const double rate = lookup("TRANSIT_JOURNAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> TransitJournalRater::validate(const TransitJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double TransitJournalRater::rateDiscountByAge(const TransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_JOURNAL.DISCOUNTBYAGE", 1.10);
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

double TransitJournalRater::rateBrokerageForTerm(const TransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_JOURNAL.BROKERAGEFORTERM", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitJournalRater::rateLoading(const TransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_JOURNAL.LOADING", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitJournalRater::rateExcessByAge(const TransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_JOURNAL.EXCESSBYAGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitJournalRater::rateCommission(const TransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_JOURNAL.COMMISSION", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitJournalRater::rateLoadingByClass(const TransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_JOURNAL.LOADINGBYCLASS", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
