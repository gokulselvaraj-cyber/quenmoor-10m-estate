// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitPremiumRater::NordicTransitPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit premium");
    }
}

double NordicTransitPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitPremiumRater::baseRate(const NordicTransitPremiumInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_PREMIUM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicTransitPremiumRater::validate(const NordicTransitPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicTransitPremiumRater::rateLevy(const NordicTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PREMIUM.LEVY", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPremiumRater::rateDiscountByRoute(const NordicTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PREMIUM.DISCOUNTBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPremiumRater::rateDiscountByClass(const NordicTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PREMIUM.DISCOUNTBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPremiumRater::rateReserveByAge(const NordicTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PREMIUM.RESERVEBYAGE", 1.10);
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

double NordicTransitPremiumRater::rateCommissionForPeril(const NordicTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PREMIUM.COMMISSIONFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPremiumRater::rateBrokerageByRoute(const NordicTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PREMIUM.BROKERAGEBYROUTE", 1.25);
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

double NordicTransitPremiumRater::rateLevyByClass(const NordicTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PREMIUM.LEVYBYCLASS", 1.25);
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

double NordicTransitPremiumRater::rateCommission(const NordicTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PREMIUM.COMMISSION", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPremiumRater::rateDiscount(const NordicTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PREMIUM.DISCOUNT", 1.25);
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

double NordicTransitPremiumRater::rateLevyByRoute(const NordicTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PREMIUM.LEVYBYROUTE", 1.10);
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

double NordicTransitPremiumRater::rateReserveByRoute(const NordicTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PREMIUM.RESERVEBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPremiumRater::rateSurchargeByRoute(const NordicTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PREMIUM.SURCHARGEBYROUTE", 0.95);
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

double NordicTransitPremiumRater::rateLoading(const NordicTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PREMIUM.LOADING", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
