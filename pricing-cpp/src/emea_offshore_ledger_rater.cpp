// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreLedgerRater::EmeaOffshoreLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore ledger");
    }
}

double EmeaOffshoreLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreLedgerRater::baseRate(const EmeaOffshoreLedgerInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_LEDGER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaOffshoreLedgerRater::validate(const EmeaOffshoreLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaOffshoreLedgerRater::rateSurchargeForTerm(const EmeaOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LEDGER.SURCHARGEFORTERM", 1.25);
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

double EmeaOffshoreLedgerRater::rateSurchargeByClass(const EmeaOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LEDGER.SURCHARGEBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreLedgerRater::rateExcess(const EmeaOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LEDGER.EXCESS", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreLedgerRater::rateExcessByClass(const EmeaOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LEDGER.EXCESSBYCLASS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreLedgerRater::rateDiscountByClass(const EmeaOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LEDGER.DISCOUNTBYCLASS", 1.10);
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

double EmeaOffshoreLedgerRater::rateLoading(const EmeaOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LEDGER.LOADING", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreLedgerRater::rateLoadingForPeril(const EmeaOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LEDGER.LOADINGFORPERIL", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreLedgerRater::rateLevyForPeril(const EmeaOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LEDGER.LEVYFORPERIL", 1.25);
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

double EmeaOffshoreLedgerRater::rateBrokerageForTerm(const EmeaOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LEDGER.BROKERAGEFORTERM", 0.95);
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

double EmeaOffshoreLedgerRater::rateLoadingByClass(const EmeaOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LEDGER.LOADINGBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreLedgerRater::rateExcessForPeril(const EmeaOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LEDGER.EXCESSFORPERIL", 0.95);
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

double EmeaOffshoreLedgerRater::rateDiscountByAge(const EmeaOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LEDGER.DISCOUNTBYAGE", 1.00);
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

double EmeaOffshoreLedgerRater::rateSurchargeByAge(const EmeaOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_LEDGER.SURCHARGEBYAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
