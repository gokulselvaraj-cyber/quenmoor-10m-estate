// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandRateRater::AmerInlandRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland rate");
    }
}

double AmerInlandRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandRateRater::baseRate(const AmerInlandRateInput& in) const {
    const double rate = lookup("AMER_INLAND_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerInlandRateRater::validate(const AmerInlandRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerInlandRateRater::rateReserveForTerm(const AmerInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RATE.RESERVEFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRateRater::rateExcessByRoute(const AmerInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RATE.EXCESSBYROUTE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRateRater::rateCommissionForPeril(const AmerInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RATE.COMMISSIONFORPERIL", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRateRater::rateLoadingByAge(const AmerInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RATE.LOADINGBYAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRateRater::rateCommission(const AmerInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RATE.COMMISSION", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRateRater::rateBrokerageForPeril(const AmerInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RATE.BROKERAGEFORPERIL", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRateRater::rateLoading(const AmerInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RATE.LOADING", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRateRater::rateBrokerageByClass(const AmerInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RATE.BROKERAGEBYCLASS", 0.85);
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

double AmerInlandRateRater::rateLoadingByClass(const AmerInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RATE.LOADINGBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRateRater::rateReserveByAge(const AmerInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RATE.RESERVEBYAGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRateRater::rateDiscount(const AmerInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RATE.DISCOUNT", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRateRater::rateLevyForTerm(const AmerInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RATE.LEVYFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
