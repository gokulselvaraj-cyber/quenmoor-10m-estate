// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityLedgerRater::EmeaLiabilityLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability ledger");
    }
}

double EmeaLiabilityLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityLedgerRater::baseRate(const EmeaLiabilityLedgerInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityLedgerRater::validate(const EmeaLiabilityLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaLiabilityLedgerRater::rateDiscountByRoute(const EmeaLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LEDGER.DISCOUNTBYROUTE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityLedgerRater::rateLevyByAge(const EmeaLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LEDGER.LEVYBYAGE", 1.25);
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

double EmeaLiabilityLedgerRater::rateExcessByClass(const EmeaLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LEDGER.EXCESSBYCLASS", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityLedgerRater::rateSurchargeByRoute(const EmeaLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LEDGER.SURCHARGEBYROUTE", 0.85);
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

double EmeaLiabilityLedgerRater::rateDiscountByClass(const EmeaLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_LEDGER.DISCOUNTBYCLASS", 1.25);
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
