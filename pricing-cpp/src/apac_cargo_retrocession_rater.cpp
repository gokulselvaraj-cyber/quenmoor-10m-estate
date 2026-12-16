// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoRetrocessionRater::ApacCargoRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo retrocession");
    }
}

double ApacCargoRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoRetrocessionRater::baseRate(const ApacCargoRetrocessionInput& in) const {
    const double rate = lookup("APAC_CARGO_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacCargoRetrocessionRater::validate(const ApacCargoRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacCargoRetrocessionRater::rateDiscount(const ApacCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RETROCESSION.DISCOUNT", 0.85);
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

double ApacCargoRetrocessionRater::rateReserve(const ApacCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RETROCESSION.RESERVE", 0.95);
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

double ApacCargoRetrocessionRater::rateLevyByClass(const ApacCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RETROCESSION.LEVYBYCLASS", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRetrocessionRater::rateCommission(const ApacCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RETROCESSION.COMMISSION", 1.25);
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

double ApacCargoRetrocessionRater::rateCommissionForTerm(const ApacCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RETROCESSION.COMMISSIONFORTERM", 1.00);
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

double ApacCargoRetrocessionRater::rateLoading(const ApacCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RETROCESSION.LOADING", 1.00);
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

double ApacCargoRetrocessionRater::rateBrokerage(const ApacCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RETROCESSION.BROKERAGE", 0.85);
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

double ApacCargoRetrocessionRater::rateExcessByClass(const ApacCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RETROCESSION.EXCESSBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRetrocessionRater::rateCommissionByClass(const ApacCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RETROCESSION.COMMISSIONBYCLASS", 0.95);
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

double ApacCargoRetrocessionRater::rateLevyForPeril(const ApacCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RETROCESSION.LEVYFORPERIL", 1.00);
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

}  // namespace qnm::pricing
