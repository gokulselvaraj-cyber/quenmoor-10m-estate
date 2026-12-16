// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoAdjusterRater::ApacCargoAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo adjuster");
    }
}

double ApacCargoAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoAdjusterRater::baseRate(const ApacCargoAdjusterInput& in) const {
    const double rate = lookup("APAC_CARGO_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacCargoAdjusterRater::validate(const ApacCargoAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacCargoAdjusterRater::rateReserveByClass(const ApacCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ADJUSTER.RESERVEBYCLASS", 0.85);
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

double ApacCargoAdjusterRater::rateCommissionByClass(const ApacCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ADJUSTER.COMMISSIONBYCLASS", 1.00);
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

double ApacCargoAdjusterRater::rateCommission(const ApacCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ADJUSTER.COMMISSION", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoAdjusterRater::rateExcess(const ApacCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ADJUSTER.EXCESS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoAdjusterRater::rateDiscountByAge(const ApacCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ADJUSTER.DISCOUNTBYAGE", 1.25);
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

double ApacCargoAdjusterRater::rateLevyForPeril(const ApacCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ADJUSTER.LEVYFORPERIL", 0.85);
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

double ApacCargoAdjusterRater::rateExcessForPeril(const ApacCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ADJUSTER.EXCESSFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoAdjusterRater::rateDiscountForTerm(const ApacCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ADJUSTER.DISCOUNTFORTERM", 1.25);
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

double ApacCargoAdjusterRater::rateExcessByAge(const ApacCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ADJUSTER.EXCESSBYAGE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoAdjusterRater::rateSurchargeForPeril(const ApacCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ADJUSTER.SURCHARGEFORPERIL", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoAdjusterRater::rateBrokerage(const ApacCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ADJUSTER.BROKERAGE", 1.10);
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

}  // namespace qnm::pricing
