// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarinePerilRater::MarinePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine peril");
    }
}

double MarinePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarinePerilRater::baseRate(const MarinePerilInput& in) const {
    const double rate = lookup("MARINE_PERIL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> MarinePerilRater::validate(const MarinePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double MarinePerilRater::rateLevyForPeril(const MarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PERIL.LEVYFORPERIL", 0.85);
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

double MarinePerilRater::rateReserveForTerm(const MarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PERIL.RESERVEFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePerilRater::rateCommissionForTerm(const MarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PERIL.COMMISSIONFORTERM", 1.00);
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

double MarinePerilRater::rateReserve(const MarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PERIL.RESERVE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePerilRater::rateDiscountByClass(const MarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PERIL.DISCOUNTBYCLASS", 1.00);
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

double MarinePerilRater::rateBrokerageByAge(const MarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PERIL.BROKERAGEBYAGE", 1.25);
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

double MarinePerilRater::rateLoadingByAge(const MarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PERIL.LOADINGBYAGE", 0.85);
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

double MarinePerilRater::rateLoadingForTerm(const MarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PERIL.LOADINGFORTERM", 0.95);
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

double MarinePerilRater::rateLevy(const MarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PERIL.LEVY", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePerilRater::rateDiscountForPeril(const MarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PERIL.DISCOUNTFORPERIL", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePerilRater::rateBrokerageForPeril(const MarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PERIL.BROKERAGEFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePerilRater::rateDiscount(const MarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PERIL.DISCOUNT", 0.85);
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

double MarinePerilRater::rateSurchargeByAge(const MarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PERIL.SURCHARGEBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
