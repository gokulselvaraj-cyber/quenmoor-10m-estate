// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandCancellationRater::EmeaInlandCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland cancellation");
    }
}

double EmeaInlandCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandCancellationRater::baseRate(const EmeaInlandCancellationInput& in) const {
    const double rate = lookup("EMEA_INLAND_CANCELLATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaInlandCancellationRater::validate(const EmeaInlandCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaInlandCancellationRater::rateBrokerageForPeril(const EmeaInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CANCELLATION.BROKERAGEFORPERIL", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCancellationRater::rateCommissionForTerm(const EmeaInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CANCELLATION.COMMISSIONFORTERM", 0.85);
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

double EmeaInlandCancellationRater::rateSurcharge(const EmeaInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CANCELLATION.SURCHARGE", 1.00);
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

double EmeaInlandCancellationRater::rateDiscountForTerm(const EmeaInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CANCELLATION.DISCOUNTFORTERM", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCancellationRater::rateCommissionByAge(const EmeaInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CANCELLATION.COMMISSIONBYAGE", 0.85);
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

double EmeaInlandCancellationRater::rateExcessByAge(const EmeaInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CANCELLATION.EXCESSBYAGE", 0.85);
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

double EmeaInlandCancellationRater::rateReserveForPeril(const EmeaInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CANCELLATION.RESERVEFORPERIL", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCancellationRater::rateCommission(const EmeaInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CANCELLATION.COMMISSION", 0.85);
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

double EmeaInlandCancellationRater::rateSurchargeForPeril(const EmeaInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CANCELLATION.SURCHARGEFORPERIL", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCancellationRater::rateLevyForPeril(const EmeaInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CANCELLATION.LEVYFORPERIL", 1.25);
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

}  // namespace qnm::pricing
