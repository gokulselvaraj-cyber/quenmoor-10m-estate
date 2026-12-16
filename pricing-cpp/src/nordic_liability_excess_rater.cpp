// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityExcessRater::NordicLiabilityExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability excess");
    }
}

double NordicLiabilityExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityExcessRater::baseRate(const NordicLiabilityExcessInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicLiabilityExcessRater::validate(const NordicLiabilityExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicLiabilityExcessRater::rateLoadingForPeril(const NordicLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXCESS.LOADINGFORPERIL", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityExcessRater::rateReserve(const NordicLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXCESS.RESERVE", 1.10);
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

double NordicLiabilityExcessRater::rateExcess(const NordicLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXCESS.EXCESS", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityExcessRater::rateDiscount(const NordicLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXCESS.DISCOUNT", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityExcessRater::rateLoadingForTerm(const NordicLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXCESS.LOADINGFORTERM", 0.85);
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

double NordicLiabilityExcessRater::rateLevyForTerm(const NordicLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXCESS.LEVYFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityExcessRater::rateExcessByRoute(const NordicLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXCESS.EXCESSBYROUTE", 1.10);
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

double NordicLiabilityExcessRater::rateLoadingByClass(const NordicLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXCESS.LOADINGBYCLASS", 0.85);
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

double NordicLiabilityExcessRater::rateCommissionByClass(const NordicLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXCESS.COMMISSIONBYCLASS", 1.10);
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

}  // namespace qnm::pricing
