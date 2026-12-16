// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityLedgerRater::AmerLiabilityLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability ledger");
    }
}

double AmerLiabilityLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityLedgerRater::baseRate(const AmerLiabilityLedgerInput& in) const {
    const double rate = lookup("AMER_LIABILITY_LEDGER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerLiabilityLedgerRater::validate(const AmerLiabilityLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerLiabilityLedgerRater::rateDiscountByAge(const AmerLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LEDGER.DISCOUNTBYAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityLedgerRater::rateSurchargeByClass(const AmerLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LEDGER.SURCHARGEBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityLedgerRater::rateExcessForTerm(const AmerLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LEDGER.EXCESSFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityLedgerRater::rateBrokerage(const AmerLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LEDGER.BROKERAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityLedgerRater::rateDiscountByRoute(const AmerLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LEDGER.DISCOUNTBYROUTE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityLedgerRater::rateLevyByRoute(const AmerLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LEDGER.LEVYBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
