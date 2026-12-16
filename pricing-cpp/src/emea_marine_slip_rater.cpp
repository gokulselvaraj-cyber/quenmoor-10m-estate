// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineSlipRater::EmeaMarineSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine slip");
    }
}

double EmeaMarineSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineSlipRater::baseRate(const EmeaMarineSlipInput& in) const {
    const double rate = lookup("EMEA_MARINE_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaMarineSlipRater::validate(const EmeaMarineSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaMarineSlipRater::rateLoadingByAge(const EmeaMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SLIP.LOADINGBYAGE", 0.85);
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

double EmeaMarineSlipRater::rateSurchargeByRoute(const EmeaMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SLIP.SURCHARGEBYROUTE", 1.10);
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

double EmeaMarineSlipRater::rateLevyByAge(const EmeaMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SLIP.LEVYBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineSlipRater::rateLoadingForPeril(const EmeaMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SLIP.LOADINGFORPERIL", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineSlipRater::rateBrokerageForTerm(const EmeaMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SLIP.BROKERAGEFORTERM", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineSlipRater::rateBrokerageForPeril(const EmeaMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SLIP.BROKERAGEFORPERIL", 1.25);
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

double EmeaMarineSlipRater::rateLoading(const EmeaMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SLIP.LOADING", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineSlipRater::rateReserveByRoute(const EmeaMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SLIP.RESERVEBYROUTE", 1.00);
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

double EmeaMarineSlipRater::rateDiscountForPeril(const EmeaMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SLIP.DISCOUNTFORPERIL", 1.00);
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

}  // namespace qnm::pricing
