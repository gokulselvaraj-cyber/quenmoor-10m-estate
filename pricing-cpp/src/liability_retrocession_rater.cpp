// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityRetrocessionRater::LiabilityRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability retrocession");
    }
}

double LiabilityRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityRetrocessionRater::baseRate(const LiabilityRetrocessionInput& in) const {
    const double rate = lookup("LIABILITY_RETROCESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> LiabilityRetrocessionRater::validate(const LiabilityRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double LiabilityRetrocessionRater::rateLevyByRoute(const LiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RETROCESSION.LEVYBYROUTE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityRetrocessionRater::rateLevyForPeril(const LiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RETROCESSION.LEVYFORPERIL", 1.00);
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

double LiabilityRetrocessionRater::rateDiscountByRoute(const LiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RETROCESSION.DISCOUNTBYROUTE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityRetrocessionRater::rateDiscountByClass(const LiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RETROCESSION.DISCOUNTBYCLASS", 0.85);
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

double LiabilityRetrocessionRater::rateReserve(const LiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RETROCESSION.RESERVE", 0.85);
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

double LiabilityRetrocessionRater::rateLoadingByRoute(const LiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RETROCESSION.LOADINGBYROUTE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
