// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityJournalRater::EmeaLiabilityJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability journal");
    }
}

double EmeaLiabilityJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityJournalRater::baseRate(const EmeaLiabilityJournalInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaLiabilityJournalRater::validate(const EmeaLiabilityJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaLiabilityJournalRater::rateReserveByClass(const EmeaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_JOURNAL.RESERVEBYCLASS", 1.00);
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

double EmeaLiabilityJournalRater::rateExcessForTerm(const EmeaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_JOURNAL.EXCESSFORTERM", 1.10);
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

double EmeaLiabilityJournalRater::rateLevyByRoute(const EmeaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_JOURNAL.LEVYBYROUTE", 0.85);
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

double EmeaLiabilityJournalRater::rateDiscountByAge(const EmeaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_JOURNAL.DISCOUNTBYAGE", 0.85);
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

double EmeaLiabilityJournalRater::rateSurchargeByAge(const EmeaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_JOURNAL.SURCHARGEBYAGE", 1.10);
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

double EmeaLiabilityJournalRater::rateLoadingForTerm(const EmeaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_JOURNAL.LOADINGFORTERM", 0.85);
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

double EmeaLiabilityJournalRater::rateBrokerageByAge(const EmeaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_JOURNAL.BROKERAGEBYAGE", 1.10);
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

double EmeaLiabilityJournalRater::rateCommissionByClass(const EmeaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_JOURNAL.COMMISSIONBYCLASS", 1.10);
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

double EmeaLiabilityJournalRater::rateBrokerageForTerm(const EmeaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_JOURNAL.BROKERAGEFORTERM", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityJournalRater::rateCommissionByRoute(const EmeaLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_JOURNAL.COMMISSIONBYROUTE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
