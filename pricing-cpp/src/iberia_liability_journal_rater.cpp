// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityJournalRater::IberiaLiabilityJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability journal");
    }
}

double IberiaLiabilityJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityJournalRater::baseRate(const IberiaLiabilityJournalInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityJournalRater::validate(const IberiaLiabilityJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double IberiaLiabilityJournalRater::rateCommissionForPeril(const IberiaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_JOURNAL.COMMISSIONFORPERIL", 0.85);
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

double IberiaLiabilityJournalRater::rateCommissionByAge(const IberiaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_JOURNAL.COMMISSIONBYAGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityJournalRater::rateLevy(const IberiaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_JOURNAL.LEVY", 1.10);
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

double IberiaLiabilityJournalRater::rateSurchargeByAge(const IberiaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_JOURNAL.SURCHARGEBYAGE", 1.10);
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

double IberiaLiabilityJournalRater::rateLevyByRoute(const IberiaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_JOURNAL.LEVYBYROUTE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityJournalRater::rateDiscountByRoute(const IberiaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_JOURNAL.DISCOUNTBYROUTE", 1.25);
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

double IberiaLiabilityJournalRater::rateBrokerageByRoute(const IberiaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_JOURNAL.BROKERAGEBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
