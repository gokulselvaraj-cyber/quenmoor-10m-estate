// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityLedgerRater::LiabilityLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability ledger");
    }
}

double LiabilityLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityLedgerRater::baseRate(const LiabilityLedgerInput& in) const {
    const double rate = lookup("LIABILITY_LEDGER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> LiabilityLedgerRater::validate(const LiabilityLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double LiabilityLedgerRater::rateExcessByAge(const LiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LEDGER.EXCESSBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityLedgerRater::rateDiscount(const LiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LEDGER.DISCOUNT", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityLedgerRater::rateCommissionByRoute(const LiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LEDGER.COMMISSIONBYROUTE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityLedgerRater::rateReserveByClass(const LiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LEDGER.RESERVEBYCLASS", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityLedgerRater::rateExcessByRoute(const LiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LEDGER.EXCESSBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityLedgerRater::rateDiscountByAge(const LiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LEDGER.DISCOUNTBYAGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityLedgerRater::rateSurcharge(const LiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LEDGER.SURCHARGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityLedgerRater::rateLoadingByRoute(const LiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LEDGER.LOADINGBYROUTE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityLedgerRater::rateLevyForTerm(const LiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LEDGER.LEVYFORTERM", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityLedgerRater::rateDiscountForTerm(const LiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LEDGER.DISCOUNTFORTERM", 0.95);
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

double LiabilityLedgerRater::rateExcess(const LiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LEDGER.EXCESS", 1.00);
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

}  // namespace qnm::pricing
