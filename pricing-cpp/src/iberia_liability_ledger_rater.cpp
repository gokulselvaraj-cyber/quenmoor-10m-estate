// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityLedgerRater::IberiaLiabilityLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability ledger");
    }
}

double IberiaLiabilityLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityLedgerRater::baseRate(const IberiaLiabilityLedgerInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_LEDGER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaLiabilityLedgerRater::validate(const IberiaLiabilityLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaLiabilityLedgerRater::rateLoadingForPeril(const IberiaLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LEDGER.LOADINGFORPERIL", 1.00);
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

double IberiaLiabilityLedgerRater::rateDiscountByAge(const IberiaLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LEDGER.DISCOUNTBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLedgerRater::rateReserveByAge(const IberiaLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LEDGER.RESERVEBYAGE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLedgerRater::rateDiscountByClass(const IberiaLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LEDGER.DISCOUNTBYCLASS", 1.25);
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

double IberiaLiabilityLedgerRater::rateReserveForPeril(const IberiaLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LEDGER.RESERVEFORPERIL", 0.85);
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

double IberiaLiabilityLedgerRater::rateLevy(const IberiaLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LEDGER.LEVY", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLedgerRater::rateLoadingByClass(const IberiaLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LEDGER.LOADINGBYCLASS", 0.95);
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

double IberiaLiabilityLedgerRater::rateDiscountForTerm(const IberiaLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LEDGER.DISCOUNTFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLedgerRater::rateLevyForPeril(const IberiaLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LEDGER.LEVYFORPERIL", 1.10);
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
