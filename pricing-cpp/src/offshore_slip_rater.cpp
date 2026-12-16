// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreSlipRater::OffshoreSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore slip");
    }
}

double OffshoreSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreSlipRater::baseRate(const OffshoreSlipInput& in) const {
    const double rate = lookup("OFFSHORE_SLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> OffshoreSlipRater::validate(const OffshoreSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double OffshoreSlipRater::rateLoadingByClass(const OffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SLIP.LOADINGBYCLASS", 1.10);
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

double OffshoreSlipRater::rateExcessForPeril(const OffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SLIP.EXCESSFORPERIL", 0.85);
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

double OffshoreSlipRater::rateCommissionForPeril(const OffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SLIP.COMMISSIONFORPERIL", 1.10);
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

double OffshoreSlipRater::rateDiscountByClass(const OffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SLIP.DISCOUNTBYCLASS", 0.95);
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

double OffshoreSlipRater::rateExcessForTerm(const OffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SLIP.EXCESSFORTERM", 1.25);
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

double OffshoreSlipRater::rateLoadingForPeril(const OffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SLIP.LOADINGFORPERIL", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreSlipRater::rateDiscountForTerm(const OffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SLIP.DISCOUNTFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreSlipRater::rateDiscountByRoute(const OffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SLIP.DISCOUNTBYROUTE", 1.25);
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

}  // namespace qnm::pricing
