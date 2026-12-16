// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineLineslipRater::MarineLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine lineslip");
    }
}

double MarineLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineLineslipRater::baseRate(const MarineLineslipInput& in) const {
    const double rate = lookup("MARINE_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> MarineLineslipRater::validate(const MarineLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double MarineLineslipRater::rateLevyByClass(const MarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LINESLIP.LEVYBYCLASS", 1.00);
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

double MarineLineslipRater::rateBrokerageForTerm(const MarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LINESLIP.BROKERAGEFORTERM", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineLineslipRater::rateLoading(const MarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LINESLIP.LOADING", 1.10);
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

double MarineLineslipRater::rateExcess(const MarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LINESLIP.EXCESS", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineLineslipRater::rateSurchargeByClass(const MarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LINESLIP.SURCHARGEBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineLineslipRater::rateLoadingByClass(const MarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LINESLIP.LOADINGBYCLASS", 0.85);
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

double MarineLineslipRater::rateCommissionForTerm(const MarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LINESLIP.COMMISSIONFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineLineslipRater::rateReserveForPeril(const MarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LINESLIP.RESERVEFORPERIL", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineLineslipRater::rateLevyForTerm(const MarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LINESLIP.LEVYFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineLineslipRater::rateCommissionByClass(const MarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LINESLIP.COMMISSIONBYCLASS", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineLineslipRater::rateLoadingForPeril(const MarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_LINESLIP.LOADINGFORPERIL", 1.00);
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

}  // namespace qnm::pricing
