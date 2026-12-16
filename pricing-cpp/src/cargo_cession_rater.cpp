// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoCessionRater::CargoCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo cession");
    }
}

double CargoCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoCessionRater::baseRate(const CargoCessionInput& in) const {
    const double rate = lookup("CARGO_CESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> CargoCessionRater::validate(const CargoCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double CargoCessionRater::rateLevyForTerm(const CargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CESSION.LEVYFORTERM", 0.95);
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

double CargoCessionRater::rateSurchargeByClass(const CargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CESSION.SURCHARGEBYCLASS", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCessionRater::rateLoadingByRoute(const CargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CESSION.LOADINGBYROUTE", 1.00);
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

double CargoCessionRater::rateDiscountByClass(const CargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CESSION.DISCOUNTBYCLASS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCessionRater::rateExcessByClass(const CargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CESSION.EXCESSBYCLASS", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCessionRater::rateLoadingByAge(const CargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CESSION.LOADINGBYAGE", 1.10);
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

double CargoCessionRater::rateBrokerageForTerm(const CargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CESSION.BROKERAGEFORTERM", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCessionRater::rateSurchargeForPeril(const CargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CESSION.SURCHARGEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
