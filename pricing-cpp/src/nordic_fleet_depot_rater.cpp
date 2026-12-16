// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetDepotRater::NordicFleetDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet depot");
    }
}

double NordicFleetDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetDepotRater::baseRate(const NordicFleetDepotInput& in) const {
    const double rate = lookup("NORDIC_FLEET_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicFleetDepotRater::validate(const NordicFleetDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicFleetDepotRater::rateBrokerageForTerm(const NordicFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEPOT.BROKERAGEFORTERM", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDepotRater::rateLevyByAge(const NordicFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEPOT.LEVYBYAGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDepotRater::rateCommission(const NordicFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEPOT.COMMISSION", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDepotRater::rateDiscount(const NordicFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEPOT.DISCOUNT", 0.85);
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

double NordicFleetDepotRater::rateExcessByClass(const NordicFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEPOT.EXCESSBYCLASS", 1.00);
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

double NordicFleetDepotRater::rateBrokerage(const NordicFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEPOT.BROKERAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDepotRater::rateLevyForTerm(const NordicFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEPOT.LEVYFORTERM", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDepotRater::rateExcessByRoute(const NordicFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEPOT.EXCESSBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDepotRater::rateLoading(const NordicFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEPOT.LOADING", 1.00);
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

double NordicFleetDepotRater::rateCommissionForTerm(const NordicFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEPOT.COMMISSIONFORTERM", 0.85);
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

double NordicFleetDepotRater::rateDiscountByClass(const NordicFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEPOT.DISCOUNTBYCLASS", 0.85);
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

double NordicFleetDepotRater::rateLoadingByRoute(const NordicFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEPOT.LOADINGBYROUTE", 1.25);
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

double NordicFleetDepotRater::rateExcessForPeril(const NordicFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEPOT.EXCESSFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDepotRater::rateDiscountForTerm(const NordicFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEPOT.DISCOUNTFORTERM", 0.95);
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

}  // namespace qnm::pricing
