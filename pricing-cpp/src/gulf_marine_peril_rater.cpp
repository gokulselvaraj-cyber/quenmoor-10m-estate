// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarinePerilRater::GulfMarinePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine peril");
    }
}

double GulfMarinePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarinePerilRater::baseRate(const GulfMarinePerilInput& in) const {
    const double rate = lookup("GULF_MARINE_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfMarinePerilRater::validate(const GulfMarinePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double GulfMarinePerilRater::rateCommissionByAge(const GulfMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PERIL.COMMISSIONBYAGE", 0.85);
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

double GulfMarinePerilRater::rateSurchargeByClass(const GulfMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PERIL.SURCHARGEBYCLASS", 0.85);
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

double GulfMarinePerilRater::rateReserveByAge(const GulfMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PERIL.RESERVEBYAGE", 0.85);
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

double GulfMarinePerilRater::rateCommissionByClass(const GulfMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PERIL.COMMISSIONBYCLASS", 0.95);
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

double GulfMarinePerilRater::rateLevy(const GulfMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PERIL.LEVY", 1.00);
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

double GulfMarinePerilRater::rateDiscountForPeril(const GulfMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PERIL.DISCOUNTFORPERIL", 1.25);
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

double GulfMarinePerilRater::rateExcessByAge(const GulfMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PERIL.EXCESSBYAGE", 1.10);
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

double GulfMarinePerilRater::rateLoadingByRoute(const GulfMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PERIL.LOADINGBYROUTE", 1.00);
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

double GulfMarinePerilRater::rateLoadingByAge(const GulfMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PERIL.LOADINGBYAGE", 1.25);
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

double GulfMarinePerilRater::rateExcessForPeril(const GulfMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PERIL.EXCESSFORPERIL", 1.10);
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

double GulfMarinePerilRater::rateDiscount(const GulfMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PERIL.DISCOUNT", 0.85);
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

double GulfMarinePerilRater::rateLevyByAge(const GulfMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PERIL.LEVYBYAGE", 0.95);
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

double GulfMarinePerilRater::rateLoadingByClass(const GulfMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PERIL.LOADINGBYCLASS", 1.10);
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

double GulfMarinePerilRater::rateCommissionByRoute(const GulfMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_PERIL.COMMISSIONBYROUTE", 1.00);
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

}  // namespace qnm::pricing
