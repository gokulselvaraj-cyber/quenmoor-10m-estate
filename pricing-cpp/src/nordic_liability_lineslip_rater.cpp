// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityLineslipRater::NordicLiabilityLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability lineslip");
    }
}

double NordicLiabilityLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityLineslipRater::baseRate(const NordicLiabilityLineslipInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_LINESLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicLiabilityLineslipRater::validate(const NordicLiabilityLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicLiabilityLineslipRater::rateLoadingForPeril(const NordicLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LINESLIP.LOADINGFORPERIL", 0.85);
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

double NordicLiabilityLineslipRater::rateSurchargeByRoute(const NordicLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LINESLIP.SURCHARGEBYROUTE", 1.10);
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

double NordicLiabilityLineslipRater::rateReserveByAge(const NordicLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LINESLIP.RESERVEBYAGE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityLineslipRater::rateLevyForPeril(const NordicLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LINESLIP.LEVYFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityLineslipRater::rateDiscountByAge(const NordicLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LINESLIP.DISCOUNTBYAGE", 1.25);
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

double NordicLiabilityLineslipRater::rateSurchargeForTerm(const NordicLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LINESLIP.SURCHARGEFORTERM", 1.00);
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

double NordicLiabilityLineslipRater::rateSurchargeByAge(const NordicLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LINESLIP.SURCHARGEBYAGE", 1.00);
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

double NordicLiabilityLineslipRater::rateReserve(const NordicLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LINESLIP.RESERVE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityLineslipRater::rateBrokerageByClass(const NordicLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LINESLIP.BROKERAGEBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityLineslipRater::rateCommissionForPeril(const NordicLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LINESLIP.COMMISSIONFORPERIL", 0.95);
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

double NordicLiabilityLineslipRater::rateReserveForTerm(const NordicLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LINESLIP.RESERVEFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityLineslipRater::rateCommissionByRoute(const NordicLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LINESLIP.COMMISSIONBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityLineslipRater::rateLevy(const NordicLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_LINESLIP.LEVY", 1.00);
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

}  // namespace qnm::pricing
