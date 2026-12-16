// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoPremiumRater::AmerCargoPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo premium");
    }
}

double AmerCargoPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoPremiumRater::baseRate(const AmerCargoPremiumInput& in) const {
    const double rate = lookup("AMER_CARGO_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerCargoPremiumRater::validate(const AmerCargoPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerCargoPremiumRater::rateLevyByRoute(const AmerCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PREMIUM.LEVYBYROUTE", 0.95);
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

double AmerCargoPremiumRater::rateReserveByClass(const AmerCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PREMIUM.RESERVEBYCLASS", 1.10);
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

double AmerCargoPremiumRater::rateCommissionForTerm(const AmerCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PREMIUM.COMMISSIONFORTERM", 1.10);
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

double AmerCargoPremiumRater::rateSurchargeByClass(const AmerCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PREMIUM.SURCHARGEBYCLASS", 1.00);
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

double AmerCargoPremiumRater::rateBrokerageByAge(const AmerCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PREMIUM.BROKERAGEBYAGE", 0.95);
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

double AmerCargoPremiumRater::rateExcessByAge(const AmerCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PREMIUM.EXCESSBYAGE", 0.95);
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

double AmerCargoPremiumRater::rateCommissionForPeril(const AmerCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PREMIUM.COMMISSIONFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPremiumRater::rateReserve(const AmerCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PREMIUM.RESERVE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPremiumRater::rateCommissionByAge(const AmerCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PREMIUM.COMMISSIONBYAGE", 1.00);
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

double AmerCargoPremiumRater::rateBrokerage(const AmerCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PREMIUM.BROKERAGE", 1.00);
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

}  // namespace qnm::pricing
