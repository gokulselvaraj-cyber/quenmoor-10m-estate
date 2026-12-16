// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerPremiumRater::IberiaBrokerPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker premium");
    }
}

double IberiaBrokerPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerPremiumRater::baseRate(const IberiaBrokerPremiumInput& in) const {
    const double rate = lookup("IBERIA_BROKER_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaBrokerPremiumRater::validate(const IberiaBrokerPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaBrokerPremiumRater::rateReserveByClass(const IberiaBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PREMIUM.RESERVEBYCLASS", 1.10);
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

double IberiaBrokerPremiumRater::rateLevyByAge(const IberiaBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PREMIUM.LEVYBYAGE", 1.00);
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

double IberiaBrokerPremiumRater::rateExcessByAge(const IberiaBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PREMIUM.EXCESSBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerPremiumRater::rateDiscountByAge(const IberiaBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PREMIUM.DISCOUNTBYAGE", 1.10);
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

double IberiaBrokerPremiumRater::rateSurchargeByClass(const IberiaBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PREMIUM.SURCHARGEBYCLASS", 0.95);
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

double IberiaBrokerPremiumRater::rateReserveByAge(const IberiaBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PREMIUM.RESERVEBYAGE", 0.95);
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

double IberiaBrokerPremiumRater::rateBrokerageByAge(const IberiaBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PREMIUM.BROKERAGEBYAGE", 0.95);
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

double IberiaBrokerPremiumRater::rateLevyByRoute(const IberiaBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PREMIUM.LEVYBYROUTE", 0.85);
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

double IberiaBrokerPremiumRater::rateLevyForPeril(const IberiaBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PREMIUM.LEVYFORPERIL", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerPremiumRater::rateCommission(const IberiaBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PREMIUM.COMMISSION", 1.00);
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

double IberiaBrokerPremiumRater::rateSurchargeForPeril(const IberiaBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PREMIUM.SURCHARGEFORPERIL", 1.00);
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

double IberiaBrokerPremiumRater::rateDiscountByClass(const IberiaBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PREMIUM.DISCOUNTBYCLASS", 1.00);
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

double IberiaBrokerPremiumRater::rateDiscountForPeril(const IberiaBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PREMIUM.DISCOUNTFORPERIL", 0.95);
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

double IberiaBrokerPremiumRater::rateBrokerageForTerm(const IberiaBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_PREMIUM.BROKERAGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
