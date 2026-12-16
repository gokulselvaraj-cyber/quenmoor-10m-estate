// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreLedgerRater::ApacOffshoreLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore ledger");
    }
}

double ApacOffshoreLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreLedgerRater::baseRate(const ApacOffshoreLedgerInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacOffshoreLedgerRater::validate(const ApacOffshoreLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacOffshoreLedgerRater::rateBrokerageByAge(const ApacOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LEDGER.BROKERAGEBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLedgerRater::rateDiscountForPeril(const ApacOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LEDGER.DISCOUNTFORPERIL", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLedgerRater::rateExcessForPeril(const ApacOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LEDGER.EXCESSFORPERIL", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLedgerRater::rateCommissionByClass(const ApacOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LEDGER.COMMISSIONBYCLASS", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLedgerRater::rateLevyForTerm(const ApacOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LEDGER.LEVYFORTERM", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLedgerRater::rateLevyByAge(const ApacOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LEDGER.LEVYBYAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLedgerRater::rateExcessForTerm(const ApacOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LEDGER.EXCESSFORTERM", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLedgerRater::rateBrokerageForTerm(const ApacOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LEDGER.BROKERAGEFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLedgerRater::rateExcess(const ApacOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LEDGER.EXCESS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLedgerRater::rateDiscountByAge(const ApacOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LEDGER.DISCOUNTBYAGE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLedgerRater::rateLoading(const ApacOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LEDGER.LOADING", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
