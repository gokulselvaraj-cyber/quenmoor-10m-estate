// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityRetrocessionRater::NordicLiabilityRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability retrocession");
    }
}

double NordicLiabilityRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityRetrocessionRater::baseRate(const NordicLiabilityRetrocessionInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicLiabilityRetrocessionRater::validate(const NordicLiabilityRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicLiabilityRetrocessionRater::rateCommissionByClass(const NordicLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RETROCESSION.COMMISSIONBYCLASS", 1.00);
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

double NordicLiabilityRetrocessionRater::rateReserveByRoute(const NordicLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RETROCESSION.RESERVEBYROUTE", 1.10);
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

double NordicLiabilityRetrocessionRater::rateBrokerage(const NordicLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RETROCESSION.BROKERAGE", 0.85);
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

double NordicLiabilityRetrocessionRater::rateExcessByRoute(const NordicLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RETROCESSION.EXCESSBYROUTE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityRetrocessionRater::rateDiscountByAge(const NordicLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RETROCESSION.DISCOUNTBYAGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityRetrocessionRater::rateLevyForPeril(const NordicLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RETROCESSION.LEVYFORPERIL", 0.85);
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

double NordicLiabilityRetrocessionRater::rateLoadingForPeril(const NordicLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RETROCESSION.LOADINGFORPERIL", 1.25);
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

double NordicLiabilityRetrocessionRater::rateExcessForTerm(const NordicLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RETROCESSION.EXCESSFORTERM", 1.00);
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

double NordicLiabilityRetrocessionRater::rateReserve(const NordicLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RETROCESSION.RESERVE", 1.00);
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

double NordicLiabilityRetrocessionRater::rateDiscountForTerm(const NordicLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RETROCESSION.DISCOUNTFORTERM", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityRetrocessionRater::rateLoadingByRoute(const NordicLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_RETROCESSION.LOADINGBYROUTE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
