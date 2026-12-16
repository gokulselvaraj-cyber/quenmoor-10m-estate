// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandQuoteRater::NordicInlandQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland quote");
    }
}

double NordicInlandQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandQuoteRater::baseRate(const NordicInlandQuoteInput& in) const {
    const double rate = lookup("NORDIC_INLAND_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicInlandQuoteRater::validate(const NordicInlandQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicInlandQuoteRater::rateSurcharge(const NordicInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_QUOTE.SURCHARGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandQuoteRater::rateExcessForTerm(const NordicInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_QUOTE.EXCESSFORTERM", 1.25);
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

double NordicInlandQuoteRater::rateReserveByClass(const NordicInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_QUOTE.RESERVEBYCLASS", 1.25);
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

double NordicInlandQuoteRater::rateReserveForTerm(const NordicInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_QUOTE.RESERVEFORTERM", 0.95);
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

double NordicInlandQuoteRater::rateLoadingByAge(const NordicInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_QUOTE.LOADINGBYAGE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandQuoteRater::rateBrokerage(const NordicInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_QUOTE.BROKERAGE", 1.25);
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

double NordicInlandQuoteRater::rateCommissionByAge(const NordicInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_QUOTE.COMMISSIONBYAGE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandQuoteRater::rateLevyForPeril(const NordicInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_QUOTE.LEVYFORPERIL", 1.25);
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

double NordicInlandQuoteRater::rateLevyByAge(const NordicInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_QUOTE.LEVYBYAGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandQuoteRater::rateExcessForPeril(const NordicInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_QUOTE.EXCESSFORPERIL", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandQuoteRater::rateDiscount(const NordicInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_QUOTE.DISCOUNT", 1.10);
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

double NordicInlandQuoteRater::rateCommission(const NordicInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_QUOTE.COMMISSION", 0.95);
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

double NordicInlandQuoteRater::rateCommissionForTerm(const NordicInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_QUOTE.COMMISSIONFORTERM", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
