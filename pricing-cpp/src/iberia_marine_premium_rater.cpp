// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarinePremiumRater::IberiaMarinePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine premium");
    }
}

double IberiaMarinePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarinePremiumRater::baseRate(const IberiaMarinePremiumInput& in) const {
    const double rate = lookup("IBERIA_MARINE_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaMarinePremiumRater::validate(const IberiaMarinePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaMarinePremiumRater::rateExcessByRoute(const IberiaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PREMIUM.EXCESSBYROUTE", 1.25);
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

double IberiaMarinePremiumRater::rateDiscountByClass(const IberiaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PREMIUM.DISCOUNTBYCLASS", 1.10);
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

double IberiaMarinePremiumRater::rateCommissionForTerm(const IberiaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PREMIUM.COMMISSIONFORTERM", 0.85);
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

double IberiaMarinePremiumRater::rateBrokerageForPeril(const IberiaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PREMIUM.BROKERAGEFORPERIL", 0.95);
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

double IberiaMarinePremiumRater::rateCommissionByRoute(const IberiaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PREMIUM.COMMISSIONBYROUTE", 1.00);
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

double IberiaMarinePremiumRater::rateLevy(const IberiaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PREMIUM.LEVY", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePremiumRater::rateDiscountByAge(const IberiaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PREMIUM.DISCOUNTBYAGE", 0.85);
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

double IberiaMarinePremiumRater::rateLevyByClass(const IberiaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PREMIUM.LEVYBYCLASS", 1.10);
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

double IberiaMarinePremiumRater::rateLoadingByAge(const IberiaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PREMIUM.LOADINGBYAGE", 1.10);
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

double IberiaMarinePremiumRater::rateExcessByAge(const IberiaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PREMIUM.EXCESSBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePremiumRater::rateReserveByRoute(const IberiaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PREMIUM.RESERVEBYROUTE", 0.95);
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

double IberiaMarinePremiumRater::rateDiscountForTerm(const IberiaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PREMIUM.DISCOUNTFORTERM", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePremiumRater::rateLoading(const IberiaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PREMIUM.LOADING", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePremiumRater::rateBrokerage(const IberiaMarinePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PREMIUM.BROKERAGE", 1.25);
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

}  // namespace qnm::pricing
