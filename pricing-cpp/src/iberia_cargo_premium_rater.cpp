// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoPremiumRater::IberiaCargoPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo premium");
    }
}

double IberiaCargoPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoPremiumRater::baseRate(const IberiaCargoPremiumInput& in) const {
    const double rate = lookup("IBERIA_CARGO_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaCargoPremiumRater::validate(const IberiaCargoPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaCargoPremiumRater::rateLoadingForTerm(const IberiaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_PREMIUM.LOADINGFORTERM", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPremiumRater::rateLoadingForPeril(const IberiaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_PREMIUM.LOADINGFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPremiumRater::rateSurchargeByRoute(const IberiaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_PREMIUM.SURCHARGEBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPremiumRater::rateExcessByClass(const IberiaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_PREMIUM.EXCESSBYCLASS", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPremiumRater::rateLoadingByClass(const IberiaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_PREMIUM.LOADINGBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPremiumRater::rateExcessForPeril(const IberiaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_PREMIUM.EXCESSFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPremiumRater::rateExcess(const IberiaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_PREMIUM.EXCESS", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPremiumRater::rateExcessByAge(const IberiaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_PREMIUM.EXCESSBYAGE", 1.25);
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

double IberiaCargoPremiumRater::rateExcessForTerm(const IberiaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_PREMIUM.EXCESSFORTERM", 1.00);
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

double IberiaCargoPremiumRater::rateSurchargeForPeril(const IberiaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_PREMIUM.SURCHARGEFORPERIL", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPremiumRater::rateCommissionForTerm(const IberiaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_PREMIUM.COMMISSIONFORTERM", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPremiumRater::rateCommissionByRoute(const IberiaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_PREMIUM.COMMISSIONBYROUTE", 0.85);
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

double IberiaCargoPremiumRater::rateBrokerageForTerm(const IberiaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_PREMIUM.BROKERAGEFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPremiumRater::rateLoadingByRoute(const IberiaCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_PREMIUM.LOADINGBYROUTE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
