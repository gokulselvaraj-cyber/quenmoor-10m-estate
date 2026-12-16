// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullPremiumRater::NordicHullPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull premium");
    }
}

double NordicHullPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullPremiumRater::baseRate(const NordicHullPremiumInput& in) const {
    const double rate = lookup("NORDIC_HULL_PREMIUM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicHullPremiumRater::validate(const NordicHullPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicHullPremiumRater::rateCommissionForTerm(const NordicHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PREMIUM.COMMISSIONFORTERM", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPremiumRater::rateLevyByRoute(const NordicHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PREMIUM.LEVYBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPremiumRater::rateReserve(const NordicHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PREMIUM.RESERVE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPremiumRater::rateBrokerage(const NordicHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PREMIUM.BROKERAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPremiumRater::rateDiscount(const NordicHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PREMIUM.DISCOUNT", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPremiumRater::rateExcessByAge(const NordicHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PREMIUM.EXCESSBYAGE", 1.00);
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

double NordicHullPremiumRater::rateLoadingForPeril(const NordicHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PREMIUM.LOADINGFORPERIL", 1.25);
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

double NordicHullPremiumRater::rateSurchargeByAge(const NordicHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PREMIUM.SURCHARGEBYAGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPremiumRater::rateCommissionByRoute(const NordicHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PREMIUM.COMMISSIONBYROUTE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPremiumRater::rateLevyByAge(const NordicHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PREMIUM.LEVYBYAGE", 1.25);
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

double NordicHullPremiumRater::rateCommission(const NordicHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PREMIUM.COMMISSION", 1.25);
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

double NordicHullPremiumRater::rateLoadingForTerm(const NordicHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PREMIUM.LOADINGFORTERM", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPremiumRater::rateBrokerageForTerm(const NordicHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PREMIUM.BROKERAGEFORTERM", 0.95);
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

double NordicHullPremiumRater::rateLevyForTerm(const NordicHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PREMIUM.LEVYFORTERM", 1.00);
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

}  // namespace qnm::pricing
