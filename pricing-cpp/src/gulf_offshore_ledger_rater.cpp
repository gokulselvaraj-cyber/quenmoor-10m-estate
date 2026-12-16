// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreLedgerRater::GulfOffshoreLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore ledger");
    }
}

double GulfOffshoreLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreLedgerRater::baseRate(const GulfOffshoreLedgerInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_LEDGER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfOffshoreLedgerRater::validate(const GulfOffshoreLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double GulfOffshoreLedgerRater::rateSurchargeByClass(const GulfOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LEDGER.SURCHARGEBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreLedgerRater::rateExcessForPeril(const GulfOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LEDGER.EXCESSFORPERIL", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreLedgerRater::rateBrokerage(const GulfOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LEDGER.BROKERAGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreLedgerRater::rateDiscountByAge(const GulfOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LEDGER.DISCOUNTBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreLedgerRater::rateExcessByRoute(const GulfOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LEDGER.EXCESSBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreLedgerRater::rateLevyByClass(const GulfOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LEDGER.LEVYBYCLASS", 0.95);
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

double GulfOffshoreLedgerRater::rateSurcharge(const GulfOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LEDGER.SURCHARGE", 1.25);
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

double GulfOffshoreLedgerRater::rateBrokerageForPeril(const GulfOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LEDGER.BROKERAGEFORPERIL", 1.10);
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

double GulfOffshoreLedgerRater::rateLevyForTerm(const GulfOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LEDGER.LEVYFORTERM", 1.25);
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

double GulfOffshoreLedgerRater::rateLevyByAge(const GulfOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LEDGER.LEVYBYAGE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreLedgerRater::rateLoadingByAge(const GulfOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LEDGER.LOADINGBYAGE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreLedgerRater::rateCommissionForPeril(const GulfOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LEDGER.COMMISSIONFORPERIL", 1.10);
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

double GulfOffshoreLedgerRater::rateCommissionByRoute(const GulfOffshoreLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_LEDGER.COMMISSIONBYROUTE", 1.10);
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

}  // namespace qnm::pricing
