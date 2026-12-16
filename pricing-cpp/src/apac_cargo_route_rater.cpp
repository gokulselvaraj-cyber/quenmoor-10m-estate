// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoRouteRater::ApacCargoRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo route");
    }
}

double ApacCargoRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoRouteRater::baseRate(const ApacCargoRouteInput& in) const {
    const double rate = lookup("APAC_CARGO_ROUTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacCargoRouteRater::validate(const ApacCargoRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacCargoRouteRater::rateExcessByRoute(const ApacCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ROUTE.EXCESSBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRouteRater::rateCommissionByClass(const ApacCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ROUTE.COMMISSIONBYCLASS", 1.10);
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

double ApacCargoRouteRater::rateSurchargeForTerm(const ApacCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ROUTE.SURCHARGEFORTERM", 1.25);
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

double ApacCargoRouteRater::rateLoadingForPeril(const ApacCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ROUTE.LOADINGFORPERIL", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRouteRater::rateSurchargeByClass(const ApacCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ROUTE.SURCHARGEBYCLASS", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRouteRater::rateSurchargeForPeril(const ApacCargoRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ROUTE.SURCHARGEFORPERIL", 1.25);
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

}  // namespace qnm::pricing
