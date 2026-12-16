// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceJournalRater::ReinsuranceJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance journal");
    }
}

double ReinsuranceJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceJournalRater::baseRate(const ReinsuranceJournalInput& in) const {
    const double rate = lookup("REINSURANCE_JOURNAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ReinsuranceJournalRater::validate(const ReinsuranceJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ReinsuranceJournalRater::rateDiscountByClass(const ReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_JOURNAL.DISCOUNTBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceJournalRater::rateExcessForTerm(const ReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_JOURNAL.EXCESSFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceJournalRater::rateCommissionForTerm(const ReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_JOURNAL.COMMISSIONFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceJournalRater::rateLoadingByAge(const ReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_JOURNAL.LOADINGBYAGE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceJournalRater::rateReserveForPeril(const ReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_JOURNAL.RESERVEFORPERIL", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceJournalRater::rateReserveByClass(const ReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_JOURNAL.RESERVEBYCLASS", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
