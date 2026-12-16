// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoPremiumRater::NordicCargoPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo premium");
    }
}

double NordicCargoPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoPremiumRater::baseRate(const NordicCargoPremiumInput& in) const {
    const double rate = lookup("NORDIC_CARGO_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicCargoPremiumRater::validate(const NordicCargoPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicCargoPremiumRater::rateLevyForTerm(const NordicCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PREMIUM.LEVYFORTERM", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPremiumRater::rateReserveByRoute(const NordicCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PREMIUM.RESERVEBYROUTE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPremiumRater::rateLevyByRoute(const NordicCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PREMIUM.LEVYBYROUTE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPremiumRater::rateBrokerageForTerm(const NordicCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PREMIUM.BROKERAGEFORTERM", 0.95);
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

double NordicCargoPremiumRater::rateCommissionForTerm(const NordicCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PREMIUM.COMMISSIONFORTERM", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPremiumRater::rateExcessByRoute(const NordicCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PREMIUM.EXCESSBYROUTE", 1.00);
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

double NordicCargoPremiumRater::rateLoading(const NordicCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PREMIUM.LOADING", 1.25);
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

double NordicCargoPremiumRater::rateBrokerageByRoute(const NordicCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PREMIUM.BROKERAGEBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPremiumRater::rateLevyForPeril(const NordicCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PREMIUM.LEVYFORPERIL", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPremiumRater::rateDiscountByRoute(const NordicCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PREMIUM.DISCOUNTBYROUTE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPremiumRater::rateCommissionByClass(const NordicCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PREMIUM.COMMISSIONBYCLASS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPremiumRater::rateReserveByClass(const NordicCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PREMIUM.RESERVEBYCLASS", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPremiumRater::rateSurchargeByRoute(const NordicCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PREMIUM.SURCHARGEBYROUTE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPremiumRater::rateLoadingByClass(const NordicCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PREMIUM.LOADINGBYCLASS", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
