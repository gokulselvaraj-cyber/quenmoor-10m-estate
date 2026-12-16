// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceJournalRater::AmerReinsuranceJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance journal");
    }
}

double AmerReinsuranceJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceJournalRater::baseRate(const AmerReinsuranceJournalInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerReinsuranceJournalRater::validate(const AmerReinsuranceJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerReinsuranceJournalRater::rateLevy(const AmerReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_JOURNAL.LEVY", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceJournalRater::rateCommissionByRoute(const AmerReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_JOURNAL.COMMISSIONBYROUTE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceJournalRater::rateReserveForPeril(const AmerReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_JOURNAL.RESERVEFORPERIL", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceJournalRater::rateDiscountForTerm(const AmerReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_JOURNAL.DISCOUNTFORTERM", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceJournalRater::rateBrokerageForTerm(const AmerReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_JOURNAL.BROKERAGEFORTERM", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceJournalRater::rateCommissionByClass(const AmerReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_JOURNAL.COMMISSIONBYCLASS", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceJournalRater::rateCommissionByAge(const AmerReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_JOURNAL.COMMISSIONBYAGE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceJournalRater::rateReserveByRoute(const AmerReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_JOURNAL.RESERVEBYROUTE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceJournalRater::rateBrokerageByRoute(const AmerReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_JOURNAL.BROKERAGEBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceJournalRater::rateSurchargeForPeril(const AmerReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_JOURNAL.SURCHARGEFORPERIL", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceJournalRater::rateLevyForTerm(const AmerReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_JOURNAL.LEVYFORTERM", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
