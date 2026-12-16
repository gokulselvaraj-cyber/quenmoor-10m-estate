// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandPremiumRater::GulfInlandPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland premium");
    }
}

double GulfInlandPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandPremiumRater::baseRate(const GulfInlandPremiumInput& in) const {
    const double rate = lookup("GULF_INLAND_PREMIUM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfInlandPremiumRater::validate(const GulfInlandPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double GulfInlandPremiumRater::rateExcessForTerm(const GulfInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_PREMIUM.EXCESSFORTERM", 1.10);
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

double GulfInlandPremiumRater::rateExcessByClass(const GulfInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_PREMIUM.EXCESSBYCLASS", 0.95);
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

double GulfInlandPremiumRater::rateCommission(const GulfInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_PREMIUM.COMMISSION", 0.85);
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

double GulfInlandPremiumRater::rateReserveForPeril(const GulfInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_PREMIUM.RESERVEFORPERIL", 1.10);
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

double GulfInlandPremiumRater::rateLevyByRoute(const GulfInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_PREMIUM.LEVYBYROUTE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandPremiumRater::rateSurchargeByRoute(const GulfInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_PREMIUM.SURCHARGEBYROUTE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandPremiumRater::rateSurchargeByClass(const GulfInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_PREMIUM.SURCHARGEBYCLASS", 1.00);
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

double GulfInlandPremiumRater::rateBrokerageForTerm(const GulfInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_PREMIUM.BROKERAGEFORTERM", 1.25);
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

double GulfInlandPremiumRater::rateDiscountByClass(const GulfInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_PREMIUM.DISCOUNTBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandPremiumRater::rateSurchargeByAge(const GulfInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_PREMIUM.SURCHARGEBYAGE", 0.85);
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

}  // namespace qnm::pricing
