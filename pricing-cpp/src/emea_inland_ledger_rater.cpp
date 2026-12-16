// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandLedgerRater::EmeaInlandLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland ledger");
    }
}

double EmeaInlandLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandLedgerRater::baseRate(const EmeaInlandLedgerInput& in) const {
    const double rate = lookup("EMEA_INLAND_LEDGER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaInlandLedgerRater::validate(const EmeaInlandLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaInlandLedgerRater::rateExcessByClass(const EmeaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LEDGER.EXCESSBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLedgerRater::rateDiscountForTerm(const EmeaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LEDGER.DISCOUNTFORTERM", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLedgerRater::rateLevyByAge(const EmeaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LEDGER.LEVYBYAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLedgerRater::rateExcessByRoute(const EmeaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LEDGER.EXCESSBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLedgerRater::rateReserveForPeril(const EmeaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LEDGER.RESERVEFORPERIL", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLedgerRater::rateLoading(const EmeaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LEDGER.LOADING", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLedgerRater::rateSurchargeForTerm(const EmeaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LEDGER.SURCHARGEFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLedgerRater::rateReserveByRoute(const EmeaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LEDGER.RESERVEBYROUTE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLedgerRater::rateExcessForPeril(const EmeaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LEDGER.EXCESSFORPERIL", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLedgerRater::rateBrokerageForPeril(const EmeaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LEDGER.BROKERAGEFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLedgerRater::rateDiscountByAge(const EmeaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LEDGER.DISCOUNTBYAGE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLedgerRater::rateReserveByClass(const EmeaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LEDGER.RESERVEBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLedgerRater::rateLoadingByClass(const EmeaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LEDGER.LOADINGBYCLASS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLedgerRater::rateCommissionByAge(const EmeaInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LEDGER.COMMISSIONBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
