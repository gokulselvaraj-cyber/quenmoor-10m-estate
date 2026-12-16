// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityJournalRater::LiabilityJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability journal");
    }
}

double LiabilityJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityJournalRater::baseRate(const LiabilityJournalInput& in) const {
    const double rate = lookup("LIABILITY_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> LiabilityJournalRater::validate(const LiabilityJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double LiabilityJournalRater::rateDiscount(const LiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_JOURNAL.DISCOUNT", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityJournalRater::rateLevy(const LiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_JOURNAL.LEVY", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityJournalRater::rateSurcharge(const LiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_JOURNAL.SURCHARGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityJournalRater::rateLoadingByClass(const LiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_JOURNAL.LOADINGBYCLASS", 1.00);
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

double LiabilityJournalRater::rateDiscountByClass(const LiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_JOURNAL.DISCOUNTBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityJournalRater::rateCommissionByClass(const LiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_JOURNAL.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityJournalRater::rateBrokerage(const LiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_JOURNAL.BROKERAGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityJournalRater::rateReserveByRoute(const LiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_JOURNAL.RESERVEBYROUTE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityJournalRater::rateSurchargeByClass(const LiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_JOURNAL.SURCHARGEBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityJournalRater::rateCommissionByRoute(const LiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_JOURNAL.COMMISSIONBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityJournalRater::rateBrokerageByClass(const LiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_JOURNAL.BROKERAGEBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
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
